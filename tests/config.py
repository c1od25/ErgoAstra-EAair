"""Check the source fragments without resolving Kconfig or fetching dependencies."""
from pathlib import Path
import re


def require(path, *names):
    lines = Path(path).read_text().splitlines()
    for name in names:
        key = "CONFIG_" + name
        values = [line for line in lines if line.startswith(key + "=")]
        if values != [key + "=y"]:
            raise SystemExit(f"{path}: expected {key}=y once, found {values}")


manifest = Path("config/west.yml").read_text()
for project in ("zmk", "ErgoAstra-Modules"):
    block = re.search(rf"(?m)^    - name: {project}\n(?:      .*\n)*", manifest)
    if not block or not re.search(r"(?m)^      revision: [a-f0-9]{40}$", block[0]):
        raise SystemExit(f"Missing commit pin for {project}")
if 'scripts/build.py" eaair "$@"' not in Path("scripts/build.sh").read_text():
    raise SystemExit("Wrong build target: expected eaair")

prefix = "boards/shields/ergoastra_v1_ble/ergoastra_v1_ble"
require(prefix + "_left.conf", "LAB_RF24_PRESET_LEFT", "ZMK_TRIMODE_HOST_HALF")
require(prefix + "_right.conf", "LAB_RF24_PRESET_RIGHT")
require(prefix + "_dongle.conf", "LAB_RF24_PRESET_DONGLE", "ZMK_SPLIT_ROLE_CENTRAL")
require("config/common.conf", "LAB_RF24_NATIVE_ESB", "ESB", "LAB_RF24_KEYMAP_SYNC")
require("config/half.conf", "ZMK_TRIMODE_STANDALONE_HALF", "ESB_MPSL_TIMESLOT")
if not re.fullmatch("[0-9a-f]{40}", Path("scripts/ea3.rev").read_text().strip()):
    raise SystemExit("Expected an EA3 commit in scripts/ea3.rev")
print("eaair: build target, pins and role fragments passed")
