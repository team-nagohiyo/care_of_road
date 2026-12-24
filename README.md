# care_of_road

個人で開発しているゲームです。

超カジュアルゲーム

## 遊び方

`develop` のオリジナル版をもとにした、縦スクロールのシューティングゲームです。画面下でカメをドラッグして遊歩道を進み、流れてくるゴミをサッカーボールで壊します。緑の通常エリアでは連射し、金色のチャージエリアでは弾に力をためます。カメのライフがなくなるとゲームオーバーです。

壊したゴミからコインが流れてくるので、カメを動かして拾います。1回のプレイで拾ったコインが累計3枚、8枚、15枚と増えるたびにゲームが一時停止し、候補3枚から強化カードを1枚選べます。カードの効果は選んだプレイ中に続きます。

ゲームオーバー時に拾ったコインが残高に加わります。タイトルのパワーアップ画面では、コインを使って弾やカメを恒久強化したり、以後のプレイで現れるカードを解放したりできます。残高、ハイスコア、購入内容は端末内に保存されます。

画面の文字には、日本語にも対応する Google Fonts の [Zen Maru Gothic](https://fonts.google.com/specimen/Zen+Maru+Gothic) を使用しています。Medium と Bold のフォントと [SIL Open Font License 1.1](Resources/fonts/ZenMaruGothic-OFL.txt) をアプリに同梱しています。

## 木道ステージの調整

木道は、中央で照準を合わせ、左右に動いてコインを集め、ゴミ箱にチャージ弾を試す順で始まります。その後は障害物の多い区間と少ない区間を10秒ごとに交互に置きます。各列には通れるレーンが残ります。カメが動ける範囲に近づいた障害物には予告の輪が出ます。

障害物の種類・耐久力・出現時刻は [GameLevelPlanner.cpp](Classes/Manager/GameLevelPlanner.cpp) で調整できます。Linuxでは計測を有効にしてプレイしたあと、出現と撃破の波、弾の使い分け、初回カードの時刻、接触までの予告時間を集計できます。

```sh
XDG_CONFIG_HOME="$(mktemp -d)" CARE_OF_WAY_LEVEL_TRACE=1 ./build/bin/MyGame 2> level-trace.log
python3 tools/level_report.py level-trace.log
```

指標の出典は、指定のQiita記事を参照している著者の実装資料です。 [「楽しさ」と「面白さ」の数理モデル評価フレームワーク](https://github.com/roripika/magnet_battle/blob/46ff20097d6a9a98cd0833843369b713f6becd49/docs/game-design.md#L328)

## Linux でのビルド

Linux 版は Axmol 2.11.8 を使用します。C++20 対応のコンパイラ、CMake 3.23 以上、Ninja、PowerShell 7.3 以上、axslcc 1.14.0 が必要です。Linux のビルド依存関係は Debian 13 では次のコマンドで導入できます。

```sh
sudo apt install build-essential cmake ninja-build git pkg-config \
  libgl-dev libx11-dev libxi-dev libxrandr-dev libxxf86vm-dev \
  libxinerama-dev libxcursor-dev libfontconfig-dev libgtk-3-dev libwebkit2gtk-4.1-dev libasound2-dev
```

`pwsh` を PATH に追加し、Linux 用の `axslcc` を展開してください。配布元は [PowerShell](https://github.com/PowerShell/PowerShell/releases) と [axslcc 1.14.0](https://github.com/axmolengine/axslcc/releases/tag/v1.14.0) です。

このリポジトリのルートで次を実行します。

```sh
git clone --depth 1 --branch v2.11.8 https://github.com/axmolengine/axmol.git ../axmol
cmake -S . -B build -G Ninja \
  -DAX_ROOT="$(realpath ../axmol)" \
  -DAXSLCC_EXE=/path/to/axslcc
cmake --build build --target MyGame
./build/bin/MyGame
```

CMake は既存の `Resources` を `build/bin/Content` にリンクし、組み込みシェーダーを `build/bin/axslc` に配置します。起動すると `My Game` ウィンドウにタイトルロゴが表示されます。

## iOS シミュレーターでのビルド

Mac に Xcode と iOS シミュレーターランタイム、CMake 3.28 以上、PowerShell、Axmol 2.11.8 用の axslcc 1.14.0 を用意します。次は Apple Silicon 向けの例です。Intel Mac では `-DARCHS=x86_64` を使います。

```sh
export AX_ROOT="$(realpath ../axmol)"
cmake -S . -B build/ios -G Xcode \
  -DAXSLCC_EXE=/path/to/axslcc \
  -DCMAKE_TOOLCHAIN_FILE="$AX_ROOT/1k/ios.cmake" \
  -DPLAT=iOS -DSIMULATOR=TRUE -DARCHS=arm64 -DDEPLOYMENT_TARGET=15.0
cmake --build build/ios --config Debug --target MyGame
```

生成された `MyGame.app` を起動済みの iOS シミュレーターにインストールすると、バンドル ID `jp.nagohiyo.care-of-road` で起動できます。

## Android デバッグ APK のビルド

JDK 17、Android SDK Platform 36、Build Tools 36.0.0、NDK 27.3.13750724、Android SDK の CMake 4.1.2、PowerShell、axslcc 1.14.0 を用意します。以下の例では、Axmol の `tools/external/axslcc` に使用中の OS 向けの axslcc を配置します。

```sh
export AX_ROOT="$(realpath ../axmol)"
export ANDROID_HOME="$HOME/Library/Android/sdk"
cd proj.android
./gradlew :app:assembleDebug
```

ARM64 向けの `app/build/outputs/apk/debug/app-debug.apk` が生成されます。x86_64 エミュレーター向けには `-P__1K_ARCHS=x86_64` を追加します。

### リリース用 AAB のビルドと Google Play への CLI アップロード

署名設定は Git 管理外の `proj.android/keystore.properties`（または環境変数 `CARE_OF_WAY_KEYSTORE_FILE` / `CARE_OF_WAY_KEYSTORE_PASSWORD` / `CARE_OF_WAY_KEY_ALIAS` / `CARE_OF_WAY_KEY_PASSWORD`）で指定します。

```sh
cd proj.android
./gradlew :app:bundleRelease
```

生成された `proj.android/app/build/outputs/bundle/release/app-release.aab` は、初回のみ Google Play Console から手動アップロードしたあと、2回目以降は CLI からアップロードできます。

```sh
export GOOGLE_PLAY_SERVICE_ACCOUNT=/path/to/google_play_service_account.json
python3 tools/publish_android_play_console.py --check
python3 tools/publish_android_play_console.py --track internal
```

##### 画面構成
- グループロゴ
- トップ画面
- ゲーム画面
- パワーアップ画面
- ランキング画面
