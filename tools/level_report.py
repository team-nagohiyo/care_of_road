#!/usr/bin/env python3
"""Summarize the latest run in each CARE_OF_WAY_LEVEL_TRACE log."""

import argparse
from collections import Counter
import math
from pathlib import Path


REACTION_FLOOR = 0.20
BUCKET_SECONDS = 10


def read_run(path):
    run = []
    for line in path.read_text(errors="replace").splitlines():
        if not line.startswith("[level] "):
            continue
        _, time, event, value = line.split()
        if event == "start":
            run = []
        run.append((float(time), event, float(value)))
    if not run:
        raise ValueError(f"{path}: no level trace records")
    return run


def action_entropy(events):
    shots = [events["normal"], events["charge"]]
    total = sum(shots)
    probabilities = [count / total for count in shots if count]
    return sum(-p * math.log2(p) for p in probabilities)


def first_time(run, name):
    return next((f"{time:.2f} 秒" for time, event, _ in run if event == name), "未到達")


def print_report(path, run):
    counts = Counter(event for _, event, _ in run)
    contacts = [value for _, event, value in run if event in {"hit", "guard"}]
    coins = max((int(value) for _, event, value in run if event == "coin"), default=0)
    elapsed = run[-1][0]

    print(f"## {path.parent.name + '/' if path.parent.name else ''}{path.stem}\n")
    print(f"- 観測時間 {elapsed:.2f} 秒、撃破 {counts['defeat']} 体、コイン {coins} 枚")
    print(f"- 最初のコイン {first_time(run, 'coin')}、最初のカード {first_time(run, 'choice')}")
    print(f"- 通常弾 {counts['normal']} 回、チャージ弾 {counts['charge']} 回、使い分け {action_entropy(counts):.2f} bit")
    if contacts:
        short = sum(value < REACTION_FLOOR for value in contacts)
        print(f"- 接触 {len(contacts)} 回、最短の危険予告 {min(contacts):.2f} 秒、0.20 秒未満 {short} 回")
    else:
        print("- 接触なし。危険予告から接触までの時間は未計測")

    print("\n| 経過秒 | 出現 | 撃破 |\n|---|---:|---:|")
    for start in range(0, math.floor(elapsed) + 1, BUCKET_SECONDS):
        end = start + BUCKET_SECONDS
        bucket = Counter(event for time, event, _ in run if start <= time < end)
        observed_end = min(elapsed, end)
        end_text = str(end) if observed_end == end else f"{observed_end:.2f}（途中）"
        print(f"| {start}–{end_text} | {bucket['spawn']} | {bucket['defeat']} |")
    print()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("logs", type=Path, nargs="+")
    args = parser.parse_args()
    try:
        runs = [(path, read_run(path)) for path in args.logs]
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print("# 木道ステージのプレイ計測\n")
    print("時間は操作開始後の実プレイ時間です。カードを選んでいる時間は含みません。\n")
    for path, run in runs:
        print_report(path, run)


if __name__ == "__main__":
    main()
