"""Offline balance check for daily stars using the public numeric seed interface."""
from collections import Counter
from datetime import date, timedelta
from statistics import median
import sys

sys.dont_write_bytecode = True
import game

# A fixed year of valid UTC dates keeps the comparison reproducible.
END = date(2026, 12, 20)
DAYS = 365
LIMIT = 20
FOCUS = (1, 3, 6)  # high UV, nutrient, cut fungus
PINS = {6: "s6+0", 1: "s1-2", 3: "s3+0"}


def treatment(delta, doses):
    """Follow the balance policy in game.py, using only observed differences."""
    if delta.get(6, 0) >= 2:
        return "6" + doses + "1"
    if delta.get(3, 0) >= 2:
        return doses + "133"
    if delta.get(1, 0) < 0:
        return "1" + doses
    return doses


def policies(seed, focus):
    for tests in ((focus,), tuple(PINS)):
        opening = "".join(PINS[t] for t in tests)
        # Stop before any live action. Only the gaps and prices shown in the
        # notebook inform the choice of which papers and treatments to use.
        slides = game.run(seed, opening)[1:]
        delta = {t: row["last_delta"] for t, row in zip(tests, slides)}
        if len(tests) == 3:
            yield "publish all", game.RESEARCH + treatment(delta, "555")

        # Publish the requested test first. Buy up to two additional doses.
        order = sorted(range(len(tests)), reverse=True,
                       key=lambda i: (tests[i] == focus, slides[i]["award"]))
        credits = 0
        for i in order:
            opening += f"p{i+1}"
            credits += slides[i]["award"]
            if credits >= 4:
                break
        refills = min(credits // 2, 2)
        name = "focus only" if len(tests) == 1 else "selective"
        yield name, opening + "d" * refills + treatment(delta, "5" * (1 + refills))


def published(trace):
    """Read the actual accepted slide and publication events in this flight."""
    slides, papers = [], set()
    for row in trace:
        op = row["op"]
        if 16 <= op < 80:
            slides.append(op // 8 - 1)
        elif 80 <= op < 83:
            papers.add(slides[op - 80])
    return papers


def balance():
    start = END - timedelta(days=DAYS - 1)
    pairs, stars = Counter(), Counter()
    costs = {"focus only": [], "publish all": [], "selective": []}
    misses = []
    for day in range(DAYS):
        seed = int((start + timedelta(days=day)).strftime("%Y%m%d"))
        focus = FOCUS[(seed // 3) % 3]
        pairs[seed % 3, focus] += 1  # objective is used for coverage only
        for name, commands in policies(seed, focus):
            trace = game.to_limit(seed, commands + "0" * 30)
            assert focus in published(trace), (seed, name, commands)
            final = trace[-1]
            if final["outcome"] == 1:
                costs[name].append(final["used"])
                if final["used"] <= LIMIT:
                    stars[name] += 1
                    continue
            if name != "focus only":
                misses.append((seed, name, final["used"], final["outcome"]))

    assert len(pairs) == 9, pairs
    print(f"Daily seeds {start} to {END}, {min(pairs.values())}–{max(pairs.values())} days per objective/focus pair")
    for name, wins in costs.items():
        print(f"  {name:<12} {len(wins)} wins, {stars[name]}/{DAYS} stars, "
              f"actions on wins min/median/max {min(wins)}/{median(wins)}/{max(wins)}")
    for seed, name, used, outcome in misses:
        print(f"  Missed star on {seed} with {name}, {used} actions, outcome {outcome}")
    assert stars["focus only"] < stars["publish all"] <= stars["selective"]
    assert stars["selective"] == DAYS, misses
    print("PASS  all nine pairings and a visible route to a star on each sampled day")


if __name__ == "__main__":
    balance()
