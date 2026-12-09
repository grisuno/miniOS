"""Provenance gate for vendored dependencies.

Every dependency matched by the scan patterns in PROVENANCE.json must have
an entry recording its origin, license and upstream. An entry whose origin
is outside the allowed policy fails, as does a scan match without an entry
and an entry no scan pattern matches. The gate never guesses provenance: it
verifies that the recorded classification is complete and allowed, so a new
or updated dependency cannot enter the tree unclassified.

Usage: python3 tools/check_provenance.py
Inputs: PROVENANCE.json (schema, policy, scan patterns, entries).
Outputs: one FAIL line per problem, or a single ok line.
Failure modes: missing or unreadable manifest, wrong schema version, empty
required field, forbidden origin, stale entry.
"""

import glob
import json
import sys


class Config:
    """Centralized tunables for the provenance gate."""

    manifest = "PROVENANCE.json"
    schema_version = 1
    schema_key = "schema"
    policy_key = "policy"
    scan_key = "scan"
    entries_key = "entries"
    allowed_key = "allowed_origins"
    required_fields = ("origin", "license", "upstream")


def load_manifest(cfg):
    """Read and return the manifest object, raising on unreadable JSON."""
    with open(cfg.manifest, "r") as handle:
        return json.load(handle)


def expand_scan(patterns):
    """Expand scan patterns to a sorted, deduplicated list of paths."""
    matches = set()
    for pattern in patterns:
        matches.update(glob.glob(pattern))
    return sorted(matches)


def check_entry(path, entry, allowed, cfg):
    """Return failure strings for one manifest entry."""
    failures = []
    if not isinstance(entry, dict):
        return [path + ": entry is not an object"]
    for field in cfg.required_fields:
        if not str(entry.get(field, "")).strip():
            failures.append(path + ": missing " + field)
    origin = str(entry.get("origin", ""))
    if origin and origin not in allowed:
        failures.append(path + ": origin '" + origin + "' is not allowed")
    return failures


def check_manifest(manifest, cfg):
    """Return failure strings for the whole manifest."""
    failures = []
    if manifest.get(cfg.schema_key) != cfg.schema_version:
        return ["manifest: unsupported schema version"]
    policy = manifest.get(cfg.policy_key, {})
    allowed = set(policy.get(cfg.allowed_key, []))
    if not allowed:
        return ["manifest: policy declares no allowed origins"]
    entries = manifest.get(cfg.entries_key, {})
    matched = expand_scan(manifest.get(cfg.scan_key, []))
    for path in matched:
        entry = entries.get(path)
        if entry is None:
            failures.append(path + ": scanned but not classified")
        else:
            failures.extend(check_entry(path, entry, allowed, cfg))
    for path in sorted(entries):
        if path not in matched:
            failures.append(path + ": classified but not scanned")
    return failures


def main():
    """Entry point used by lint and CI."""
    cfg = Config()
    try:
        manifest = load_manifest(cfg)
    except (OSError, ValueError) as error:
        print("FAIL: cannot read " + cfg.manifest + ": " + str(error))
        return 1
    failures = check_manifest(manifest, cfg)
    for failure in failures:
        print("FAIL: " + failure)
    if failures:
        return 1
    print("provenance gate: ok")
    return 0


if __name__ == "__main__":
    sys.exit(main())
