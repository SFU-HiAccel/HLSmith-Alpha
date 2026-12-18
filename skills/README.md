# Skill packs

`hlsmith_skills.json` is the packaged skill pack (137 skills). Each skill has:

| Field | Meaning |
|---|---|
| `id` | Stable name. Other skills refer to it. |
| `pattern` | What is going wrong in the design and how it shows up. |
| `strategy` | What to change, why it helps, and what to watch for. |
| `guards` | What not to do, and when the skill does not apply. |
| `required_steps` | The checks and edits to make, in order. |
| `template` | Optional before/after code. |
| `kind`, `confidence`, `bottleneck_kinds`, `tags`, `applicable_*`, `origin` | Metadata used to select skills. |

A custom pack is selected by setting `HLSMITH_SKILL_PACK=/path/to/pack.json`. The file is `{"schema": "1.1", "skills": [ ... ]}` with the fields above; only `id`, `pattern` and `strategy` are required. `HLSMITH_SKILL_PACK=none` runs without skills.
