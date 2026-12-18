"""The repository ships its licence files: Apache-2.0 for the code, AGPL-3.0 for the LightningSim patches."""
from hlsmith.config import REPO


def test_apache_license_at_the_root():
    t = (REPO / "LICENSE").read_text()
    assert "Apache License" in t and "Version 2.0, January 2004" in t
    assert (REPO / "NOTICE").is_file()


def test_agpl_license_next_to_the_lightningsim_patches():
    t = (REPO / "third_party" / "lightningsim" / "LICENSE").read_text()
    assert "GNU AFFERO GENERAL PUBLIC LICENSE" in t and "Version 3, 19 November 2007" in t


def test_readme_names_both_licences():
    t = (REPO / "README.md").read_text()
    assert "Apache License 2.0" in t and "AGPL-3.0" in t
