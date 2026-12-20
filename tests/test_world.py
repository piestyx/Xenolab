"""Probe the *linked assembly*, independent of its own acceptance filter."""

from collections import defaultdict
import struct
import subprocess
import sys

P, B, F, N, T, U, E = range(7)
UV, FEED, TOXIN, PAIR, SCRUB = range(5)
RECIPE = struct.Struct("<16iQ56s")
HABITAT = struct.Struct("<7i36s")


def sample(actions, start=1, count=200):
    """Run the same branch on a contiguous seed range."""
    payload = struct.pack("<QII", start, count, len(actions)) + bytes(map(int, actions))
    out = subprocess.check_output(["build/test_world"], input=payload, timeout=10)
    offset = 0
    result = {}
    for seed in range(start, start + count):
        recipe = RECIPE.unpack_from(out, offset)
        offset += RECIPE.size
        assert recipe[16] == seed and recipe[17] == bytes(56) and recipe[15] == 0
        assert recipe[:2] == (seed % 5, seed % 3)
        trace = []
        for _ in range(len(actions) + 1):
            *observables, padding = HABITAT.unpack_from(out, offset)
            offset += HABITAT.size
            assert padding == bytes(36)
            assert all(0 <= x <= 1000 for x in observables), (seed, actions, observables)
            trace.append(observables)
        result[seed] = (recipe, trace)
    assert offset == len(out)
    return result


def graph(r):
    # Recover signed edge list from slots, without consulting the generator.
    edges = {(F, E): r[2], (U, E): r[3], (E, P): r[4], (T, P): -r[5],
             (T, B): -r[6], (B, T): -r[7], (N, P): r[8], (F, T): r[9],
             (U, T): r[11], (P, N): -r[12], (B, N): r[13]}
    assert all(edges[e] > 0 for e in ((F, E), (U, E), (E, P)))
    assert all(edges[e] < 0 for e in ((T, P), (T, B), (B, T)))
    return {edge: w for edge, w in edges.items() if w}


def stability(base):
    shapes, families = set(), set()
    for seed, (r, trace) in base.items():
        families.add(r[:2])
        edges = graph(r)
        assert 6 <= len(edges) <= 8
        assert all(30 <= abs(w) <= 120 for w in edges.values())
        for node, cap in enumerate([3, 2, 2, 2, 2, 0, 2]):
            incoming = [abs(w) for (_, dst), w in edges.items() if dst == node]
            assert len(incoming) <= cap and sum(incoming) <= 200, (seed, node)
        if seed <= 50:
            shapes.add(tuple((edge, w > 0) for edge, w in edges.items()))

        # Compare accumulated parental contributions before each tick.
        weights = sorted(abs(w) * sum(row[src] for row in trace[:5])
                         for (src, dst), w in edges.items() if dst == P)
        assert sum(weights) > 0 and 5 * sum(weights[-2:]) >= 3 * sum(weights)
        assert any(abs(trace[30][i] - trace[0][i]) >= 50 for i in (P, T, B))
        assert any(p < 800 or t > 200 or b < 200 for p, b, _, _, t, *_ in trace[1:61])
        streak = 0
        for row in trace[1:]:
            streak = streak + 1 if row[P] >= 950 else 0
            assert streak <= 30, seed
    assert len(shapes) >= 8, shapes
    assert len(families) == 15
    print(f"{len(shapes)} signed topologies in seeds 1..50, all 15 families")


def signatures(base):
    # Give each branch the same three passive ticks before the intervention.
    branches = {a: sample("000" + a + "000000") for a in ("0", "1", "2", "3", "4", "6", "61")}
    bright = sample("1000")
    modes = set()
    uv_pass = harm_pass = joint_pass = 0
    archetype = defaultdict(list)
    for seed, (r, trace) in base.items():
        kind = r[0]
        archetype[kind].append(seed)
        delta = {}
        for action, batch in branches.items():
            rec, rows = batch[seed]
            assert rec == r and rows[:4] == trace[:4]
            delta[action] = rows[6 + len(action)][P] - trace[3][P]
        up, low, fed, cut = (delta[k] for k in ("1", "2", "3", "61"))
        assert abs(cut) <= abs(up) + 40, seed
        if seed <= 20 and abs(up - low) >= 5:
            uv_pass += 1
        feed_effect = fed - delta["0"]
        assert (feed_effect >= 30 if r[8] else abs(feed_effect) <= 2), seed
        poisoned = branches["4"][seed][1]
        bacteria = poisoned[7][B] - trace[3][B]
        assert bacteria <= -30, seed
        if 10 <= seed <= 20:
            joint_pass += bacteria <= -10 and up >= 0
            harm_pass += (min(row[P] for row in poisoned[4:]) <= trace[3][P] - 10
                          or poisoned[10][P] <= trace[3][P] + 20)
        if kind == UV:
            assert up >= fed + 5, seed
        if kind == FEED:
            assert fed >= up + 10, seed
        if kind == PAIR:
            assert up >= cut - delta["6"] + 10, seed
        if kind in (TOXIN, SCRUB):
            assert (poisoned[10][P] <= trace[3][P] + 20
                    or poisoned[10][B] <= trace[3][B] - 10), seed
        if r[11]:
            diff = bright[seed][1][4][T] - trace[4][T]
            assert (diff >= 5 if r[11] > 0 else diff <= -5), (seed, diff)
            if seed <= 100:
                modes.add(r[11] > 0)
    assert len(archetype) == 5 and min(map(len, archetype.values())) >= 3
    assert uv_pass >= 14 and joint_pass >= 8 and harm_pass >= 8
    assert len(modes) == 2
    print(f"UV signature {uv_pass}/20, joint signs {joint_pass}/11, toxin harm {harm_pass}/11, both UV modes")


def invariants():
    actions = "13456702" * 16
    cases = sample(actions)
    assert cases == sample(actions)
    assert sample("123456780", 2**64 - 1, 1) == sample("123456780", 2**64 - 1, 1)
    for seed, (_, rows) in cases.items():
        uv = 500
        for action, before, after in zip(actions, rows, rows[1:]):
            uv = {"1": 1000, "2": 0}.get(action, uv)
            assert after[U] == uv
            if action == "5":
                assert after[T] <= before[T]
            if action == "6" or before[F] == 0:
                assert after[F] == 0
    for _, rows in sample("45" * 5).values():
        for before, after in zip(rows[1::2], rows[2::2]):
            assert after[T] <= before[T]


def sweep():
    """Test reachability on the world alone, ignoring supplies and instrument error."""
    def holds(mission, trace):
        streak = 0
        for plant, bacteria, _, _, toxin, *_ in trace[1:]:
            reached = (plant >= 600, toxin <= 150, plant >= 250 and bacteria >= 250)
            streak = streak + 1 if reached[mission] else 0
            if streak == 3:
                return True
        return False

    saved = set()
    for policy in ("0", "1", "3"*24, "555", "555133", "65551", "1555"):
        winners = set()
        for start in range(0, 30000, 1000):
            batch = sample(policy.ljust(24, "0"), start, 1000)
            for seed, (recipe, trace) in batch.items():
                if holds(recipe[1], trace):
                    winners.add(seed)
        print(f"{policy:24} {len(winners):5}/30000")
        if "5" not in policy:
            assert not winners
        saved.update(winners)
    assert len(saved) == 30000
    print("PASS  at least one tested sequence reaches the target on every sampled world")


if __name__ == "__main__":
    if sys.argv[1:] == ["--sweep"]:
        sweep()
        sys.exit(0)
    baseline = sample("0" * 80)
    stability(baseline)
    signatures(baseline)
    invariants()
    print("PASS  independent world probes, seeds 1..200")
