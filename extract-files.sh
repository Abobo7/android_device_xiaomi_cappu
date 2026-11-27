#!/bin/bash
set -e

DEVICE=cappu
VENDOR=xiaomi

MY_DIR="${BASH_SOURCE%/*}"
if [[ ! -d "${MY_DIR}" ]]; then MY_DIR="${PWD}"; fi

LINEAGE_ROOT="${MY_DIR}/../../.."
HELPER="${LINEAGE_ROOT}/vendor/lineage/build/tools/extract_utils.sh"

SRC="${1:-adb}"

if [ -f "${HELPER}" ]; then
    source "${HELPER}"
    setup_vendor "${DEVICE}" "${VENDOR}" "${LINEAGE_ROOT}" false true
    extract "${MY_DIR}/proprietary-files.txt" "${SRC}" "${SECTION}"
    "${MY_DIR}/setup-makefiles.sh"
else
    echo "[clean-room] Running standalone ELF DT_NEEDED + dlopen + firmware closure extractor from ${SRC}..."
    python3 "${MY_DIR}/../tools/scan_cappu_vendor_closure.py" "${SRC}"
fi
