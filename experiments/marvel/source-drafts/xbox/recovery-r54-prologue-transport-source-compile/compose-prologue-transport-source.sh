#!/usr/bin/env bash
set -euo pipefail
# Paths: exact immutable historical R47 source root, new empty sibling,
# mapped source-drafts root. No original user content, actual link or guest.
r="$1";q="$2";drafts="$3";d="$drafts/xbox/recovery-r54-prologue-transport-source-compile";old="$drafts/xbox/recovery-r47-future-prologue-roster-source-compile"
(cd "$r";sha256sum -c "$old/PROLOGUE-ROSTER-SOURCE-SHA256SUMS")
mkdir "$q"
for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
h="$drafts/high/recovery-r71";h2="$drafts/high/recovery-r77"
(cd "$h";sha256sum -c SHA256SUMS)
(cd "$h2";sha256sum -c SHA256SUMS)
for p in "$h/original-prologue-start-energy-packet-occurrence.opt-in.patch" "$h2/original-prologue-hero-energy39-source-transport.opt-in.patch";do
  patch --batch --forward --dry-run --fuzz=0 -p1 -d "$q/egr-stage" < "$p"
  patch --batch --forward --fuzz=0 -p1 -d "$q/egr-stage" < "$p"
done
cp "$h/"marvel_product_prologue_packet10.{c,h} "$q/egr-stage/experiments/marvel/"
cp "$d/build-prologue-transport-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$d/PROLOGUE-TRANSPORT-STAGED-SOURCE-SHA256SUMS")
