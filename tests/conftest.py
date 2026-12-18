"""Shared test setup: every test starts without HLSMITH_* variables and never reads the repository's own `.env`."""
import os
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))


@pytest.fixture(autouse=True)
def clean_env(monkeypatch):
    for k in list(os.environ):
        if k.startswith("HLSMITH_"):
            monkeypatch.delenv(k)


@pytest.fixture
def settings(tmp_path):
    """Settings built from defaults only (an empty .env file in tmp_path)."""
    from hlsmith.config import Settings
    return Settings.load(tmp_path / "no.env")
