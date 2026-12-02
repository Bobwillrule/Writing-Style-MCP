# Writing Style MCP implementation plan

This plan breaks [TECHNICAL_DESIGN.md](TECHNICAL_DESIGN.md) into phases sized for one coherent Git commit each. Phase 1 provides the Windows build. Phase 2 is next, and Desktop compatibility will be tested in Phase 3.

Implement the core phases in order. Each commit includes its feature, any schema migration it needs, focused verification, and instructions needed to use it. Keep the project buildable between commits. Suggested commit messages below describe the intended completed work. Record observed results and any remaining host limitation when completing a phase.

## Build order

| Design milestone | Phases | Result |
| --- | --- | --- |
| M0 | 1–3 | A C++ tool can be called from Desktop Work |
| M1 | 4–8 | Samples can be imported, analyzed, retrieved, and deleted locally |
| M2 | 9–10 | ChatGPT can draft using an approved style profile and eligible examples |
| M3 | 11–15 | Profile history and saved corrections support reviewed learning |
| M4 | 16–17 | Evaluation and installation evidence support an initial release |
| Later folder support | 18–19 | A registered folder can be refreshed manually |
| Optional experiments | 20–23 | Semantic search, folder watching, or capture from ordinary revision requests |

## Phase 1 · Establish the C++ build

Suggested commit `build: initialize C++20 project and Windows presets`

Create CMake targets for `style_core`, `style_cli`, and `style_mcp`, with a minimal version or help command. Add an MSVC Windows preset, a pinned vcpkg baseline, JSON dependency configuration, and CTest setup. Ignore build outputs and runtime data. Document the commands required to configure, build, and run the binaries.

Complete when a clean checkout builds and both executables report their version. Verify a checkout path containing spaces. Use synthetic data throughout development.

Verified on Windows x64 with MSVC 19.44 and CMake 3.31.6 in a checkout whose path contains spaces. Both version commands returned 0.1.0 and both CTest checks passed. The verification build used a local installation of upstream nlohmann/json 3.12.0. The default vcpkg restore still needs a run with network access or a populated cache.

## Phase 2 · Implement a synthetic MCP server

Suggested commit `feat: expose synthetic style context over stdio`

Implement the MCP lifecycle, version negotiation, tool discovery, and a synthetic `get_style_context` response containing a fresh process marker. Bound request size, validate the context and intent arguments, handle malformed messages, and keep diagnostics on stderr. The tool returns structured content and matching text. Reuse an appropriate maintained C++ protocol implementation if one meets the required behavior and licensing.

Complete when a standalone MCP client can initialize, discover, and call the tool. Check protocol errors, unknown tools, invalid arguments, EOF shutdown, and clean stdout. Record the supported protocol revision.

## Phase 3 · Prove the Desktop connection

Suggested commit `feat: package and verify Desktop Work plugin`

Package the executable with plugin metadata, MCP launch configuration, and a repo marketplace entry using the current documented host format. Install locally and invoke the synthetic tool from a drafting request in Desktop Work. Record the app build, OS, account conditions, mode, and observed result in a compatibility document.

Complete the Desktop gate when the fresh marker reaches ChatGPT, including after an app restart and in a new thread. Track other modes separately. If Desktop Work is blocked, commit the reproducible setup and failure evidence, leave M0 open, and continue independent CLI development. Phase 10 and the Desktop release claim remain dependent on this gate passing. Any tunnel experiment requires its own scoped plan.

## Phase 4 · Add local storage and configuration

Suggested commit `feat: initialize local corpus storage`

Add SQLite with FTS5 enabled, schema versioning, migrations, foreign keys, and bounded lock handling. Provide a CLI initialization command for the per-user data directory. Store corpus records, chunks, settings, and profile revisions. Default excerpt sharing to off. Establish separate writable CLI and read-only lookup access paths.

Complete when initialization is repeatable, data survives a restart, supported migrations succeed, and unsupported versions produce actionable errors. Verify failed writes roll back and runtime data stays outside the repository.

## Phase 5 · Import and manage individual samples

Suggested commit `feat: import and manage writing samples`

Accept selected UTF-8 `.txt` and `.md` files up to 1 MiB, with a required context. Preview the text and let the user exclude passages before confirming. Store normalized text with stable IDs and a context-scoped SHA-256 duplicate check. Add listing, inspection, and deletion of imported snapshots.

Complete when a user can import an email, inspect it after restart, and delete it. Check cancellation, invalid encoding, size limits, duplicate imports, and filenames containing spaces. Clarify snapshot behavior in CLI help.

## Phase 6 · Derive style observations

Suggested commit `feat: analyze writing patterns by context`

Measure sentence and paragraph lengths, contractions, punctuation, greetings, sign-offs, and list or heading usage. Aggregate per document before combining by context. Present evidence counts and source IDs. Label sparse contexts and begin suggesting observations after three distinct samples.

Complete when deterministic fixtures produce explainable observations and one long document cannot dominate the aggregate. Verify names and topic-specific facts remain content. Refresh observations after imports and deletion.

## Phase 7 · Review and activate style rules

Suggested commit `feat: approve and edit style profiles`

Add CLI review of observations, editing and approval of proposed rules, and direct entry of global or context-specific preferences. Persist approved revisions and their evidence links. Resolve context-specific preferences against global defaults and return the active version. Keep candidate observations separate from active rules.

Complete when a user can approve a short-paragraph preference, add an explicit punctuation preference, restart, and retrieve both. Verify unapproved suggestions have no effect. Deletion invalidates affected inferred rules and historical evidence, while direct user preferences remain independently editable.

## Phase 8 · Index and retrieve writing examples

Suggested commit `feat: retrieve permitted examples with SQLite FTS5`

Chunk samples at paragraph and sentence boundaries and add the FTS index, including a migration or rebuild for previously imported samples. Filter by context and sharing permissions before BM25 ranking. Add global and per-sample excerpt settings, representative fallback selection, and the two-source, 1,200-character output cap. The general context returns global rules and an empty excerpt list.

Complete when lexical queries retrieve eligible excerpts and every permission combination behaves correctly. Check empty queries, literal treatment of query terms, no-match fallback, old samples, and Unicode boundaries. Keep sample, chunk, and FTS writes or deletions transactional.

## Phase 9 · Assemble and preview style context

Suggested commit `feat: export bounded writing style context`

Combine active rules, profile version, evidence status, and eligible examples into the shared response contract. Add a CLI preview and text export suitable for pasting into ChatGPT. Explain what a tool response shares before first use. Bound rule output as well as excerpts and make truncation visible.

Complete when the user can inspect exactly what will be sent for email, application, technical, and general requests. Check sparse and empty corpora, precedence, and excerpt permissions. Export provides the manual drafting path if Desktop integration is blocked.

## Phase 10 · Connect real context to Desktop drafting

Suggested commit `feat: serve local style profiles through MCP`

Replace the synthetic response with the shared context assembler. Keep the corpus connection read-only and advertise clear tool descriptions. Treat excerpts as sample data and take drafting facts from the current request. Give missing or incompatible databases actionable errors without leaking paths or text.

Complete when Desktop Work drafts in each supported writing context using synthetic corpus fixtures. Verify a committed CLI change is visible on the next call and concurrent imports yield a consistent read snapshot. Requires the Phase 3 Desktop gate.

## Phase 11 · Add profile history and restoration

Suggested commit `feat: review and restore style profile revisions`

Show differences between proposed and active rules, list prior revisions, and restore a selected version as a new revision. Validate evidence against the current corpus during restoration. Apply the same checks after deleting samples.

Complete when approval and restoration survive restarts and a historical revision cannot restore deleted sample evidence or unsupported inferred rules.

## Phase 12 · Store pending revision feedback locally

Suggested commit `feat: store and review draft revision feedback`

Create the separate feedback store and a locally controlled capture setting. Support recording an original draft, revised draft, correction, and writing context through a CLI path. Validate encoding and size, deduplicate identical submissions, and expose inspection and deletion. Keep these records outside the excerpt index.

Complete when records survive restart, retries create one record, and deletion removes the saved pair. Establish stable feedback IDs for later evidence references. The CLI must be able to remove dependent rule evidence consistently once Phase 15 adds those links.

## Phase 13 · Capture requested revisions through MCP

Suggested commit `feat: capture explicitly saved revisions from ChatGPT`

Expose `record_revision` when local capture is enabled. Limit its writes to pending feedback and keep style lookup read-only. Provide host instructions for an explicit request such as “Rewrite this without em dashes and save that feedback.” Return a feedback ID and save status, and handle declined or failed saves while preserving the user's rewrite.

Complete when a Desktop Work conversation stores the actual original, revised draft, and correction. Test disabled capture, missing draft context, retries, invalid payloads, and errors. Verify that ordinary rewriting without a request to save does not trigger capture in the supported workflow. Requires Phase 10.

## Phase 14 · Compare drafts and suggest preferences

Suggested commit `feat: suggest style preferences from revision evidence`

Compute readable local differences and associate candidate preferences with the user's correction. Start with explicit punctuation, phrase replacement, and length requests that can be verified against the diff. Retain unfamiliar or ambiguous corrections for manual review. Track repeated evidence across distinct pairs, avoiding duplicate counts. Make global scope a candidate only when the user's words express a standing preference.

Complete when an em-dash correction suggests the intended punctuation preference and incidental paragraph shortening creates no unrelated preference. Include one-off requests, conflicting corrections, and explicit standing instructions in fixtures. Record the initial repetition threshold as a configurable heuristic. This phase uses local deterministic analysis, with human review for broader natural-language interpretation.

## Phase 15 · Turn reviewed feedback into profile revisions

Suggested commit `feat: promote approved revision feedback into style rules`

Extend the CLI review flow to accept, edit, or reject feedback-derived suggestions. Link approved rules to the feedback evidence and publish them through the existing profile revision mechanism. Keep repeated approval idempotent. Coordinate feedback deletion and profile evidence cleanup across the two stores with an interruption-safe operation that can resume after restart.

Complete when a saved correction becomes an approved rule and affects a later Desktop draft. Verify rejection, deletion of supporting feedback, conflicting rules, interruption recovery, and restoration against deleted evidence.

## Phase 16 · Evaluate drafting quality and performance

Suggested commit `test: evaluate style adaptation and retrieval performance`

Add 12 held-out prompts across the three writing contexts and a repeatable comparison procedure for plain ChatGPT, profile-only guidance, and guidance with examples. Split evaluation by source document. Randomize output order for author review and record style preference, factual errors, and verbatim borrowing. Benchmark local lexical calls on 10,000 synthetic chunks with hardware and warm p95 timing recorded.

Complete when results are documented, including whether excerpt retrieval wins a majority against profile-only guidance with zero new factual errors in that set. Assess the proposed 250 ms latency target from measurements. Record whether missed paraphrased queries justify semantic search. Fix discovered defects in their owning phases before claiming release readiness.

## Phase 17 · Prepare the initial release

Suggested commit `docs: document installation and verified release behavior`

Document clean Windows build and installation, importing samples, sharing controls, profile review, correction capture, and deletion. Include synthetic examples, the compatibility matrix, dependency notices, and the maintainer-approved code license. Explain plaintext local storage, data passed to ChatGPT, and deletion limits.

Complete when the documented path works from a clean checkout and all core checks pass. Verify the actual Desktop drafting and feedback flows again for the recorded app build. A public directory submission remains a separate distribution step subject to the host's requirements.

## Phase 18 · Register folder sources

Suggested commit `feat: register local folders as writing sources`

Add CLI registration, listing, and removal of folder registrations, each with an assigned context. Scan top-level `.txt` and `.md` files and preview additions, modifications, and missing files. Record stable source associations and hashes. Keep paths confined to the selected folder, including when encountering links or Windows junctions.

Complete when a folder can be registered and scanned repeatedly with a stable change preview. Verify unavailable directories and unsupported files. Removing a registration preserves samples until the user explicitly chooses to delete them.

## Phase 19 · Apply manual folder refreshes

Suggested commit `feat: refresh registered writing folders`

Apply reviewed additions and changes using the existing preview and import pipeline, including passage exclusions. Skip unchanged content and preserve sample identity on updates. Let the user choose removal of snapshots for missing files. Treat an unavailable folder as a scan failure. Reassess affected profile evidence after replacement or removal and keep sharing off for newly discovered samples.

Complete when add, edit, delete, cancel, and repeated refresh behave consistently. Report per-file outcomes and make interruption recovery safe to retry. Treat changed excerpts as requiring renewed sharing permission before returning their new contents.

## Optional phases

These phases follow evidence or a further product decision. They are independent of the initial release. Keep each as its own commit when selected.

| Phase | Suggested commit | Scope and completion check |
| --- | --- | --- |
| 20 | `feat: generate local embeddings for retrieval` | If Phase 16 finds useful semantic gaps, add a licensed, pinned ONNX model and matching tokenizer using CPU inference. Version vectors and rebuild them safely. Verify offline operation after explicit model setup and lexical fallback when assets are unavailable. |
| 21 | `feat: combine semantic and lexical example retrieval` | Depends on Phase 20. Add exact cosine ranking and reciprocal rank fusion while retaining context and permission filters. Compare against the lexical baseline and verify deletion, model upgrades, and rebuilds. Enable only with measured benefit. |
| 22 | `feat: watch registered sample folders` | Depends on Phase 19 and a decision to offer watching. Define the watcher lifetime explicitly, debounce file events, and reconcile on restart through the refresh logic. Verify changes still follow the selected review and sharing policy. |
| 23 | `test: evaluate capture from ordinary revision requests` | Depends on Phase 15 and explicit session opt-in. Experiment with tool instructions that recognize corrections without repeating “save that feedback.” Measure missed captures and unintended captures in Desktop Work. Record results before deciding whether to ship this behavior. |

## How to complete a phase

Before implementation, inspect the current repository and the previous phase's actual results. Implement the phase through the user-facing CLI or MCP entry point. Run focused checks that cover the feature and its failure cases, update usage instructions, and review the diff for unrelated changes. Mark a phase complete only when its stated checks have evidence. Commit the resulting coherent change with the suggested message or a more precise description of the work performed.
