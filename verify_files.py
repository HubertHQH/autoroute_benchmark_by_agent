"""Check the published KiCad payload and the independent per-net exports."""
from pathlib import Path
import csv
import hashlib

ROOT = Path(__file__).resolve().parent
BOARDS = {f"K{i:02}" for i in range(1, 31)}


def rows(path):
    with (ROOT / path).open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.DictReader(stream))


def check(value, context):
    if not value:
        raise ValueError(context)


def digest(path):
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for piece in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(piece)
    return h.hexdigest()


def verify_payload():
    catalog = rows("files.csv")
    check(len(catalog) == 30 and {r["board"] for r in catalog} == BOARDS, "files.csv")
    groups = dict(input="inputs", fixed="R2/fixed", adaptive="R2/adaptive",
                  R3="R3/boards", R4="R4/boards")
    for group, prefix in groups.items():
        manifest = rows(prefix + "/manifest.csv")
        check(len(manifest) == len({r["path"] for r in manifest}), prefix)
        boards = {}
        for r in manifest:
            key, name = r["board"], r["path"]
            path = (ROOT / name).resolve()
            check(key in BOARDS and path.parent == ROOT / prefix / key, name)
            check(path.stat().st_size == int(r["bytes"]), name)
            check(digest(path) == r["sha256"], name)
            if path.suffix == ".kicad_pcb":
                check(key not in boards, name)
                boards[key] = r
        check(set(boards) == BOARDS, prefix)
        for item in catalog:
            check(boards[item["board"]]["path"] == item[group], item)
        if group in ("input", "R3", "R4"):
            for round_id in (("R3", "R4") if group == "input" else (group,)):
                metrics = rows(round_id + "/metrics.csv")
                selected = [m for m in metrics if m["group"] ==
                            {"input": "input", "R3": "60", "R4": "R4"}[group]
                            and (group != "R4" or m["budget_min"] == "60")]
                check({m["board"] for m in selected} == BOARDS, round_id)
                for m in selected:
                    key = m["board"]
                    check(m["sha256"] == boards[key]["sha256"], (prefix, key))
                    if group != "input":
                        check(any(r["board"] == key and r["path"].endswith(".kicad_pro")
                                  and r["sha256"] == m["rule_hash"] for r in manifest),
                              (prefix, key, "effective project settings"))
        print(f"{prefix}: 30 PCBs and {len(manifest)-30} companion files verified")


def verify_nets():
    for group in ("R2", "R3", "R4"):
        metrics = rows(group + "/metrics.csv")
        nets = {k: rows(f"{group}/nets/{k}.csv") for k in BOARDS}
        count = 0
        for m in metrics:
            key = m.get("board", m.get("id"))
            variant = m.get("variant", m.get("group"))
            if group == "R4" and variant == "R3" and m["budget_min"] != "60":
                continue  # R4 stores only the final frozen comparator at net level.
            if variant == "R4":
                variant = m["budget_min"]
            baseline = "initial_open" if group == "R2" else "input_open"
            targets = [r for r in nets[key] if int(r[baseline] or 0)]
            done = [r for r in targets if r[variant + "_open"] == "0"]
            critical = lambda items: sum(r["critical"].lower() == "true" for r in items)
            values = (len(targets), len(done), critical(targets), critical(done))
            fields = ("nd", "done", "crit", "cdone") if group == "R2" else (
                "targets", "done", "critical", "cdone")
            check(values == tuple(int(m[f]) for f in fields), (group, key, variant, values))
            count += 1
        print(f"{group}: {count} net and critical-net count comparisons verified")


if __name__ == "__main__":
    verify_payload()
    verify_nets()
    for board in BOARDS:
        for f in ("index.html", "geometry.js"):
            check((ROOT / "viewer" / board / f).stat().st_size > 0, (board, f))
    print("30 offline viewers present.")
