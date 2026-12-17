"""Package the built loader into the Homebrew Channel app zip:
apps/sms_fastany/{boot.dol, meta.xml, icon.png}.

Usage: package_launcher.py --boot-dol boot.dol --out-zip out.zip
"""
import argparse
import sys
import zipfile
from pathlib import Path

LAUNCHER_DIR = Path(__file__).resolve().parent.parent / "launcher"
APP_NAME = "apps/sms_fastany"


def main(argv):
    ap = argparse.ArgumentParser(description="Package the launcher HBC app zip.")
    ap.add_argument("--boot-dol", required=True)
    ap.add_argument("--out-zip", required=True)
    args, _ = ap.parse_known_args(argv)
    files = {
        "boot.dol": Path(args.boot_dol).read_bytes(),
        "meta.xml": (LAUNCHER_DIR / "meta.xml").read_bytes(),
        "icon.png": (LAUNCHER_DIR / "icon.png").read_bytes(),
    }
    with zipfile.ZipFile(args.out_zip, "w", zipfile.ZIP_DEFLATED) as z:
        for name, data in sorted(files.items()):
            z.writestr(f"{APP_NAME}/{name}", data)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
