# Skills

A skill pack is one JSON file: `{"schema": "1.1", "skills": [ ... ]}`. The packaged pack is `skills/hlsmith_skills.json` (137 skills).

## Fields

| Field | Meaning |
|---|---|
| `id` | Stable name, unique in the pack. Skills refer to each other by id. |
| `pattern` | What is going wrong in the design and how it shows up. Required. |
| `strategy` | What to change, why it helps, what to watch for. Required. |
| `guards` | List: what not to do, when the skill does not apply. |
| `required_steps` | List: the checks and edits to make, in order. |
| `template` | Optional before/after code. |
| `kind`, `confidence`, `bottleneck_kinds`, `tags`, `applicable_fpgas`, `applicable_versions`, `origin` | Metadata. `confidence: avoid` with `kind: avoid_rule` marks a rule about what not to do. |

The packaged pack carries no usage statistics.

## Writing a custom pack

1. Copy `skills/hlsmith_skills.json` or start from `{"schema": "1.1", "skills": []}`.
2. Add skills with at least `id`, `pattern` and `strategy`; keep list fields as lists.
3. Point to it: `HLSMITH_SKILL_PACK=/path/to/pack.json` (shell or `.env`).
4. Build a new workspace; the pack is copied to `knowledge/skills.json` inside it. Packs are copied when the workspace is built, so rebuild after editing.

`HLSMITH_SKILL_PACK=none` builds the workspace without a `knowledge/` folder and the brief says no pack is provided. `python -m hlsmith.doctor` reports whether the pack file exists.
