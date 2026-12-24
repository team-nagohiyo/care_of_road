#!/usr/bin/env python3
"""Google Play Console へ AAB (Android App Bundle) をアップロードする CLI ツール。

Google Play Developer API (androidpublisher v3) を使用して、
edits.insert -> edits.bundles.upload -> edits.tracks.update -> edits.commit
の一連の流れを実行する。

事前準備:
  1. 初回のみ Google Play Console の GUI から新規アプリを作成し、初回 AAB をアップロードする。
  2. Google Play Console の「ユーザーと権限」でサービスアカウントにリリース権限を付与する。
  3. 依存パッケージをインストールする:
       pip install google-auth google-api-python-client

使い方:
  # 接続・トラック状況の確認（アップロードなし）
  python3 tools/publish_android_play_console.py \
      --service-account /path/to/google_play_service_account.json \
      --check

  # AAB を内部テストトラックへアップロード
  python3 tools/publish_android_play_console.py \
      --service-account /path/to/google_play_service_account.json \
      --track internal

  # 既にアップロード済みの versionCode を別トラックへ昇格
  python3 tools/publish_android_play_console.py \
      --service-account /path/to/google_play_service_account.json \
      --promote-version-code 1 \
      --track production
"""

import argparse
import os
import socket
import sys
from pathlib import Path

from google.oauth2 import service_account
from googleapiclient.discovery import build
from googleapiclient.http import MediaFileUpload

SCOPES = ["https://www.googleapis.com/auth/androidpublisher"]
DEFAULT_PACKAGE_NAME = "jp.nagohiyo.care_of_way"
DEFAULT_AAB_PATH = Path("proj.android/app/build/outputs/bundle/release/app-release.aab")

# 大容量 AAB のレジューマブルアップロード中に httplib2 の既定タイムアウトで切れないよう延長する。
socket.setdefaulttimeout(300)


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument(
        "--package-name",
        default=DEFAULT_PACKAGE_NAME,
        help=f"対象パッケージ名（既定: {DEFAULT_PACKAGE_NAME}）",
    )
    parser.add_argument(
        "--aab",
        default=DEFAULT_AAB_PATH,
        type=Path,
        help=f"アップロードする .aab ファイルのパス（既定: {DEFAULT_AAB_PATH}）",
    )
    parser.add_argument(
        "--promote-version-code",
        default=None,
        help="新規アップロードせず、既に Google Play 側にある指定 versionCode を対象トラックへ割り当てる。",
    )
    parser.add_argument(
        "--track",
        default="internal",
        choices=["internal", "alpha", "beta", "production"],
        help="配信先トラック（既定: internal）",
    )
    parser.add_argument(
        "--service-account",
        default=os.environ.get("GOOGLE_PLAY_SERVICE_ACCOUNT"),
        type=Path,
        help="サービスアカウントの JSON 鍵ファイルパス（未指定時は環境変数 GOOGLE_PLAY_SERVICE_ACCOUNT を参照）",
    )
    parser.add_argument(
        "--release-notes",
        default=None,
        help="リリースノート（日本語、省略可）",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="アップロードを行わず、API 接続権限と現在のトラック状況のみ確認する。",
    )
    return parser.parse_args()


def main() -> int:
    args = parse_args()

    if not args.service_account:
        print(
            "[ERROR] --service-account または環境変数 GOOGLE_PLAY_SERVICE_ACCOUNT を指定してください",
            file=sys.stderr,
        )
        return 1
    if not args.service_account.is_file():
        print(f"[ERROR] サービスアカウント鍵が見つかりません: {args.service_account}", file=sys.stderr)
        return 1

    if not args.check and not args.promote_version_code:
        if not args.aab.is_file():
            print(f"[ERROR] AAB ファイルが見つかりません: {args.aab}", file=sys.stderr)
            return 1

    credentials = service_account.Credentials.from_service_account_file(
        str(args.service_account), scopes=SCOPES
    )
    service = build("androidpublisher", "v3", credentials=credentials)
    edits = service.edits()

    print(f"[1/4] edit 作成中... (package={args.package_name})")
    edit = edits.insert(packageName=args.package_name, body={}).execute()
    edit_id = edit["id"]
    print(f"      edit_id={edit_id}")

    if args.check:
        try:
            tracks_response = edits.tracks().list(editId=edit_id, packageName=args.package_name).execute()
            tracks = tracks_response.get("tracks", [])
            print(f"[OK] API 接続成功。現在のトラック数: {len(tracks)}")
            for track in tracks:
                name = track.get("track", "(unknown)")
                releases = track.get("releases", [])
                summary = ", ".join(
                    f"{r.get('status')}:{r.get('versionCodes', [])}" for r in releases
                ) or "なし"
                print(f"  - {name}: {summary}")
        finally:
            edits.delete(editId=edit_id, packageName=args.package_name).execute()
        return 0

    try:
        if args.promote_version_code:
            version_code = args.promote_version_code
            print(f"[2/4] 新規アップロードをスキップ（既存 versionCode={version_code} を昇格）")
        else:
            size_mb = args.aab.stat().st_size / 1_000_000
            print(f"[2/4] AAB アップロード中... ({args.aab}, {size_mb:.1f}MB)")
            media = MediaFileUpload(
                str(args.aab),
                mimetype="application/octet-stream",
                resumable=True,
                chunksize=8 * 1024 * 1024,
            )
            bundle_response = edits.bundles().upload(
                editId=edit_id, packageName=args.package_name, media_body=media
            ).execute()
            version_code = bundle_response["versionCode"]
            print(f"      versionCode={version_code}")

        print(f"[3/4] トラック ({args.track}) へ割り当て中...")
        release_body: dict = {
            "releases": [
                {
                    "versionCodes": [str(version_code)],
                    "status": "completed",
                }
            ]
        }
        if args.release_notes:
            release_body["releases"][0]["releaseNotes"] = [
                {"language": "ja-JP", "text": args.release_notes}
            ]

        edits.tracks().update(
            editId=edit_id,
            packageName=args.package_name,
            track=args.track,
            body=release_body,
        ).execute()

        print("[4/4] edit 確定中...")
        commit_response = edits.commit(editId=edit_id, packageName=args.package_name).execute()
        print(f"      committed edit_id={commit_response['id']}")
    except Exception:
        print("[!] エラー発生、edit を破棄します...", file=sys.stderr)
        try:
            edits.delete(editId=edit_id, packageName=args.package_name).execute()
        except Exception as cleanup_error:
            print(f"[!] edit 破棄にも失敗: {cleanup_error}", file=sys.stderr)
        raise

    print(f"\n完了: versionCode={version_code} を track={args.track} へ公開しました。")
    return 0


if __name__ == "__main__":
    sys.exit(main())
