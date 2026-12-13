"""Compare source and presented positions sampled on the exact same frames."""
import argparse
import csv
import math
from collections import defaultdict
from pathlib import Path


def compare(path):
    groups = defaultdict(list)
    previous = {}
    timestamps = {}
    with path.open(newline="", encoding="ascii") as stream:
        for row in csv.reader(stream):
            if len(row) != 13:
                raise ValueError("Incomplete profile. Wait for capture to finish.")
            frame, clock, _, _, actor, sprite, pose, x, z, u, v, _, _ = row
            frame = int(frame)
            timestamps[frame] = float(clock)
            sample = (frame, sprite, pose, float(x), float(z), float(u), float(v))
            last = previous.get(actor)
            previous[actor] = sample
            if not last or last[0]+1 != frame or last[1] != sprite:
                continue
            # Count only an uninterrupted pair of Run samples. Include the
            # frames the legacy engine actually repeats, even on slow updates.
            if pose == last[2] == "1":
                groups[sprite].append((math.dist(sample[3:5], last[3:5]),
                                       math.dist(sample[5:], last[5:])))
    if not groups:
        raise ValueError("No consecutive moving samples")
    # Multiple monsters share one clock sample. Ignore gaps in which all
    # monsters were outside the sampling radius, and don't infer a stall.
    intervals = sorted(1000 * (time - timestamps[f-1])
                       for f, time in timestamps.items() if f-1 in timestamps)
    print(f"sampled_frames={len(timestamps)} monsters={len(previous)}")
    if intervals and sum(intervals) > 0:
        print(f"intervals={len(intervals)} mean_fps={1000*len(intervals)/sum(intervals):.2f} "
              f"frame_p95_ms={intervals[math.ceil(.95*len(intervals))-1]:.2f} "
              f"frame_max_ms={intervals[-1]:.2f}")
    print("sprite,pairs,raw_held,shown_held,raw_p95,shown_p95,raw_max,shown_max")
    groups["all"] = [pair for rows in groups.values() for pair in rows]
    for sprite, pairs in sorted(groups.items()):
        raw, shown = map(sorted, zip(*pairs))
        # Subpixel error from the five-decimal CSV must not count as movement.
        i = math.ceil(.95 * len(pairs))-1
        print(f"{sprite},{len(pairs)},{sum(d<1e-4 for d in raw)},{sum(d<1e-4 for d in shown)},"
              f"{raw[i]:.5f},{shown[i]:.5f},{raw[-1]:.5f},{shown[-1]:.5f}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", nargs="?", type=Path,
                        default=Path(__file__).resolve().parents[2] / "build/world-regression/monster-walk.csv")
    compare(parser.parse_args().csv)
