import json
from pathlib import Path

PACK = Path(__file__).resolve().parent.parent / "skills" / "hlsmith_skills.json"
LIST_FIELDS = ("guards", "required_steps", "tags", "bottleneck_kinds", "applicable_fpgas", "applicable_versions")
FORBIDDEN_FIELDS = ("occurrences", "sec_pass", "mean_advantage", "last_used_at")


def skills():
    return json.loads(PACK.read_text())["skills"]


def test_count():
    assert len(skills()) == 137


def test_required_fields():
    for s in skills():
        for f in ("id", "pattern", "strategy"):
            assert isinstance(s.get(f), str) and s[f].strip(), (s.get("id"), f)


def test_no_usage_statistics():
    for s in skills():
        for f in FORBIDDEN_FIELDS:
            assert f not in s, (s["id"], f)


def test_old_project_name_absent():
    text = PACK.read_text().lower()
    assert "c2" + "hls" not in text


def test_ids_unique():
    ids = [s["id"] for s in skills()]
    assert len(ids) == len(set(ids))


def test_list_fields_are_lists():
    for s in skills():
        for f in LIST_FIELDS:
            if f in s:
                assert isinstance(s[f], list), (s["id"], f)
                assert all(isinstance(x, str) for x in s[f]), (s["id"], f)
