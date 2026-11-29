from __future__ import annotations

import scripts.session_finalize as sf


def _seed(root):
    (root / "progress").mkdir(parents=True, exist_ok=True)
    (root / "progress" / "report.json").write_text("{}")
    (root / "objdiff.json").write_text('{"units": []}')


def _clobber(root):
    """Stand-in for progress.sh: rewrite both files the regen touches."""
    (root / "progress" / "report.json").write_text('{"lean": true}')
    (root / "objdiff.json").write_text('{"units": ["new"]}')


def test_returns_true_when_canonical(monkeypatch, tmp_path):
    _seed(tmp_path)
    monkeypatch.setattr(sf, "report_is_canonical", lambda root: True)
    monkeypatch.setattr(sf.subprocess, "run", lambda *a, **k: None)
    assert sf.regen_report(tmp_path) is True


def test_lean_report_returns_false(monkeypatch, tmp_path):
    _seed(tmp_path)
    monkeypatch.setattr(sf, "report_is_canonical", lambda root: False)
    calls = []

    def run(*a, **k):
        calls.append(a[0])
        _clobber(tmp_path)
    monkeypatch.setattr(sf.subprocess, "run", run)
    assert sf.regen_report(tmp_path) is False
    # default: a lean report restores both files to their contents before the
    # run, without git (the script never runs git)
    assert (tmp_path / "progress" / "report.json").read_text() == "{}"
    assert (tmp_path / "objdiff.json").read_text() == '{"units": []}'
    assert not any("git" in c for c in calls)


def test_no_revert_when_opted_out(monkeypatch, tmp_path):
    _seed(tmp_path)
    monkeypatch.setattr(sf, "report_is_canonical", lambda root: False)
    calls = []

    def run(*a, **k):
        calls.append(a[0])
        _clobber(tmp_path)
    monkeypatch.setattr(sf.subprocess, "run", run)
    ok = sf.regen_report(tmp_path, revert_on_noncanonical=False)
    assert ok is False
    assert (tmp_path / "progress" / "report.json").read_text() == '{"lean": true}'
    assert not any("git" in c for c in calls)
