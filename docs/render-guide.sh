#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# For documentation authors only. Builds and installers use the reviewed PDF.
set -euo pipefail
cd "$(dirname "$0")/.."
export LC_ALL=C.UTF-8
for tool in jq gs fc-match pyftsubset inkscape qpdf pdfinfo pdftotext; do
    command -v "$tool" >/dev/null || { echo "Missing authoring tool $tool" >&2; exit 1; }
done
test "$(git rev-parse HEAD:common)" = "$(awk '$1=="COMMON_REVISION" {print $3}' Makefile)"
if [[ -e common/.git ]]; then
    test "$(git -C common rev-parse HEAD)" = "$(git rev-parse HEAD:common)"
    git -C common diff --quiet HEAD -- documentation-tools/temporal-guide.sh
fi
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
bash common/documentation-tools/temporal-guide.sh clock "$work/base.pdf" "$PWD"
pdfinfo "$work/base.pdf" | grep -Eq '^Pages:[[:space:]]+1[[:space:]]*$'

# Leave the reserved areas clear of the text produced by Common.
pdftotext -bbox "$work/base.pdf" - | awk -F'"' '
    /<word / && (($4 < 323 && $8 > 204 && $6 > 442) || ($4 < 786 && $8 > 690)) {
        print "Guide text overlaps the illustration" > "/dev/stderr"
        exit 1
    }'

# Restrict the illustration font to the characters in the SVG. This keeps
# Unicode extraction unambiguous when several code points share a glyph.
family='Liberation Sans:weight=bold'
face=$(fc-match -f '%{file}' "$family")
index=$(fc-match -f '%{index}' "$family")
[[ $(fc-match -f '%{family}' "$family") == 'Liberation Sans' ]] || { echo "Missing $family" >&2; exit 1; }
mkdir -p "$work/fonts" "$work/cache"
grep -oE '>[^<>]+</text>' docs/ILLUSTRATION.svg | sed -e 's/^>//' -e 's@</text>$@@' > "$work/labels"
pyftsubset "$face" --font-number="$index" --text-file="$work/labels" \
    --output-file="$work/fonts/labels.ttf" --layout-features='' --no-hinting \
    --desubroutinize --no-glyph-names --no-recalc-timestamp --no-recommended-glyphs
printf '<fontconfig><dir>%s/fonts</dir><cachedir>%s/cache</cachedir></fontconfig>\n' \
    "$work" "$work" > "$work/fonts.conf"
FONTCONFIG_FILE="$work/fonts.conf" inkscape docs/ILLUSTRATION.svg \
    --export-area-page --export-filename="$work/art.pdf"
qpdf "$work/base.pdf" --overlay "$work/art.pdf" -- --deterministic-id \
    --object-streams=generate --recompress-flate --compression-level=9 "$work/guide.pdf"
qpdf --check "$work/guide.pdf"
pdftotext -layout "$work/guide.pdf" "$work/page"
if grep -F -e '??' -e '�' "$work/page"; then exit 1; fi
sed -E 's/[[:space:]]+/ /g' "$work/page" > "$work/normal"
while IFS= read -r label; do
    label=$(tr -s ' ' <<< "$label")
    grep -Fq -- "$label" "$work/normal" || { echo "Lost text $label" >&2; exit 1; }
done < "$work/labels"
mkdir -p build
install -m644 "$work/guide.pdf" build/GUIDE.pdf
echo 'build/GUIDE.pdf is the single-page illustration. Keep the full manual in docs/GUIDE.pdf.'
