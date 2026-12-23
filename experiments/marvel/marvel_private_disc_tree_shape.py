"""Prep-only exclusive disc tree shape over trusted caller observations."""

_ALLOWED = frozenset("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._- ")


def _parts(name: str) -> tuple[str, ...]:
    if type(name) is not str or not name:
        raise ValueError("missing exact relative disc name")
    parts = tuple(name.split("/"))
    for component in parts:
        if (
            not component
            or component in (".", "..")
            or component[0] == " "
            or component[-1] in " ."
            or any(ch not in _ALLOWED for ch in component)
        ):
            raise ValueError("unsupported relative disc component")
    return parts


def qualify_exclusive_disc_tree(
    actual_loader_data_root: str,
    expected_regular_paths: tuple[str, ...],
    observed_closed_tree: tuple[tuple[str, str], ...],
) -> bool:
    """Compare genuine path/type observations, not content or tool results.

    Caller supplies the actual copied loader root, the complete approved
    staged files, and an independent complete closed tree from that root.
    Only plain file and dir kinds qualify. No filesystem access, mutable
    tree race guarantee, or physical XDVDFS compatibility claim.
    """
    try:
        root = _parts(actual_loader_data_root)
        if len(root) != 1 or root[0].lower() == "default.xbe":
            return False

        expected: dict[str, tuple[str, str]] = {}
        files: set[str] = set()
        for path in expected_regular_paths:
            parts = _parts(path)
            if path in files:
                return False
            if parts != ("default.xbe",) and (len(parts) < 2 or parts[0] != root[0]):
                return False
            files.add(path)
            for depth in range(1, len(parts) + 1):
                member = "/".join(parts[:depth])
                kind = "file" if depth == len(parts) else "dir"
                previous = expected.setdefault(member.lower(), (member, kind))
                if previous != (member, kind):
                    return False
        if "default.xbe" not in files or len(files) < 2:
            return False

        seen: set[str] = set()
        for path, kind in observed_closed_tree:
            _parts(path)
            if kind not in ("file", "dir"):
                return False
            key = path.lower()
            if key in seen or expected.get(key) != (path, kind):
                return False
            seen.add(key)
        return len(seen) == len(expected)
    except (TypeError, ValueError):
        return False
