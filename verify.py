"""Check published counts and replay timed selections with the standard library."""

import csv
import json
import statistics
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BOARDS = [f"K{i:02d}" for i in range(1, 31)]
MINUTES = ("5", "15", "30", "60")
COUNTS = "initial missing targets done critical cdone".split()


def read(name):
    with (ROOT / name).open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.DictReader(stream))


def check(condition, context):
    if not condition:
        raise ValueError(f"Check failed for {context}")


def aggregate(rows):
    sums = {k: sum(int(row[k]) for row in rows) for k in COUNTS}
    full = sum(int(r["missing"]) == 0 for r in rows)
    clean = sum(int(r["missing"]) == int(r["drc_errors"]) == 0 for r in rows)
    return dict(sums, n=len(rows), full=full, clean=clean,
                cc=100 * (1 - sums["missing"] / sums["initial"]),
                nc=100 * sums["done"] / sums["targets"],
                cq=100 * sums["cdone"] / sums["critical"])


def compare(rows, expected, label):
    actual = aggregate(rows)
    for key, value in actual.items():
        check(abs(value - float(expected[key])) < 0.00001, (label, key, value))
    return actual


def replay(method, groups):
    events = defaultdict(list)
    for e in read(f"{method}/verified.csv"):
        e["rank"] = json.loads(e["rank"])
        events[e["board"]].append(e)
    if method == "R3":
        source = {(r["board"], r["trial"], r["sha256"])
                  for r in read("R3/attempts.csv") if r["state"] == "accepted"}
    else:
        source = {(r["board"], r["candidate"], r["pcb_sha"])
                  for r in read("R4/candidates.csv") if r["eligible"] == "True"}
    check(source == {(b, e["trial"], e["sha256"]) for b in events for e in events[b]},
          f"{method} eligible submissions")
    for b in BOARDS:
        base = groups["input"][b]
        for minute in MINUTES:
            tag = f"{method}_{minute}"
            row = groups[tag][b]
            valid = [e for e in events[b] if float(e["verified_s"]) <= 60 * int(minute)
                     and e["rank"][0] < int(base["missing"])]
            pick = min(valid, key=lambda e: e["rank"], default=None)
            if pick:
                check(row["trial"] == pick["trial"] and row["sha256"] == pick["sha256"],
                      (tag, b, "winner"))
                check(float(row["verified_s"]) == float(pick["verified_s"]), (tag, b, "time"))
                check([int(row["missing"]), -int(row["done"]), -int(row["cdone"])]
                      == pick["rank"][:3], (tag, b, "rank"))
            else:
                check(row["trial"] == "input" and row["sha256"] == base["sha256"]
                      and row["missing"] == base["missing"], (tag, b, "fallback"))
    print(f"{method}: 120 checkpoint selections verified")


def main():
    groups = defaultdict(dict)
    for r in read("R4/metrics.csv"):
        tag = r["group"] + ("_" + r["budget_min"] if r["budget_min"] else "")
        check(r["board"] not in groups[tag], (tag, r["board"], "duplicate"))
        groups[tag][r["board"]] = r
    check(len(groups) == 10, "R4 series count")
    original = read("R3/metrics.csv")
    check(len(original) == 180, "R3 record count")
    for r in original:
        key = r["group"]
        row = groups["R3_" + key if key in MINUTES else key][r["board"]]
        for field in COUNTS + ["sha256", "rule_hash", "drc_errors", "trial"]:
            check(row[field] == r[field], (r["board"], key, field))
    controls = {r["board"]: r for r in read("R2/controls.csv")}
    for r in read("R2/metrics.csv"):
        b = r["id"]
        tag = {"strict": "R2_fixed", "result": "R2_adaptive",
               "initial": "R2_input", "reference": "R2_human"}[r["variant"]]
        r.update(initial=controls[b]["initial_missing"], targets=r["nd"],
                 critical=r["crit"], drc_errors=r["errors"])
        groups[tag][b] = r
        if tag in ("R2_fixed", "R2_adaptive"):
            col = "optimized_" + tag[3:] + "_missing"
            check(controls[b][col] == r["missing"] and not json.loads(r["added"]), (b, tag))
    for tag, table in groups.items():
        check(sorted(table) == BOARDS, tag)
        for b, r in table.items():
            full = int(r["missing"]) == 0
            clean = full and int(r["drc_errors"]) == 0
            check((str(full), str(clean)) == (r["full"], r["clean"]), (b, tag))
    for item in read("summary.csv"):
        tag = item["workflow"]
        result = compare(list(groups[tag].values()), item, tag)
        print(f"{tag:12} {result['full']:2} full, {result['clean']} clean, "
              f"{result['cc']:.2f}% CCR, {result['nc']:.2f}% NCR")
    for method in ("R3", "R4"):
        replay(method, groups)
    for r in read("R3/summary.csv"):
        tag = "human" if r["group"] == "human" else "R3_" + r["group"]
        compare(list(groups[tag].values()), r, tag)

    active = [r["board"] for r in read("R4/sessions.csv") if r["state"] == "completed"]
    samples = {"all": BOARDS, "uninterrupted": active, "complete_sessions": active,
               "complex_valid": [b for b in active if b >= "K21"]}
    for i in (0, 10, 20):
        samples[f"{BOARDS[i]}-{BOARDS[i+9]}"] = BOARDS[i:i+10]
    for omit in ("K10", "K30"):
        samples["excl_" + omit] = [b for b in BOARDS if b != omit]
    for r in read("R4/summary.csv"):
        tag = "R4_" + r["series"] if r["series"] in MINUTES else r["series"]
        compare([groups[tag][b] for b in samples[r["sample"]]], r, (r["sample"], tag))
    for r in read("R4/paired.csv"):
        boards = samples[r["sample"]]
        left, right = (groups[m + "_" + r["minutes"]] for m in ("R3", "R4"))
        diff = [int(left[b]["missing"]) - int(right[b]["missing"]) for b in boards]
        counts = [sum(d > 0 for d in diff), diff.count(0), sum(d < 0 for d in diff), sum(diff)]
        check(counts == [int(r[k]) for k in ("fewer", "equal", "more", "reduction")],
              (r["sample"], r["minutes"]))
    pairs = read("R4/matched_pairs.csv")
    check(len(pairs) == 337 and len({r["board"] for r in pairs}) == 12, "pair sample")
    for k, expected in (("R4", 0.455635), ("human", 0.025153)):
        check(statistics.median(float(r[k]) for r in pairs) == expected, k)
    print("Subgroup totals, paired connection counts and length medians verified.")


if __name__ == "__main__":
    main()
