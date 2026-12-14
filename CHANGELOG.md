# Changelog

All notable changes to OmniAgent are documented in this file.

## [0.1.0] — 2026-12-14

### Added
- Initial project skeleton: CMake (3.24+), vcpkg manifest, C++20.
- MIT License, README, SECURITY, CONTRIBUTING, CODE_OF_CONDUCT.
- GitHub Actions CI workflows (Windows + Linux).
- Data-driven provider registry loader (`providers/*.json`).
- OpenAI-compatible adapter with SSE streaming.
- Anthropic, Gemini, Cohere, Ollama, Azure OpenAI, AWS Bedrock, custom adapters.
- 300+ provider/model sources + `scripts/validate_registry.py`.
- Smart routing engine: priority, round-robin, lowest cost, lowest latency, free-first, combos.
- Multiple API keys per provider with rotation.
- Circuit breaker, health tracking (p50/p95 latency), success/failure rates, cost tracking.
- **Automatic failover** to next best eligible provider with failure classification, scoring, cooldown, privacy controls, streaming recovery.
- Router configuration via `config/routing.json`.
- Agent loop: plan → tool call → observe → reflect → respond.
- Sandboxed tools: file read/write, shell (approval-gated), HTTP fetch, calculator, clipboard.
- MCP client (stdio transport).
- SQLite-backed conversation history, summarization, Markdown/JSON export.
- Local OpenAI-compatible gateway (`/v1/chat/completions`, `/v1/models`, `/v1/embeddings`) with failover headers.
- Dear ImGui UI: dockable panels (Chat, Agent Trace, Providers, Routing, Models, Usage, Tools/MCP, Logs, Settings), streaming tokens, Markdown rendering, dark/light themes, command palette.
- Unit + integration tests (Catch2): registry, router, circuit breaker, secrets, path sandboxing, adapter translation, failover simulation.
- CodeQL, gitleaks, dependabot in CI.
