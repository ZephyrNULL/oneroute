# OmniAgent

Native desktop AI agent workspace and universal AI gateway/router.

[![CI](https://github.com/omniagent/omniagent/actions/workflows/build.yml/badge.svg)](https://github.com/omniagent/omniagent/actions)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://isocpp.org/)

> ![screenshot-placeholder](docs/screenshots/placeholder.png)
> *OmniAgent desktop UI — dockable Chat, Agent Trace, Providers, Routing, Usage dashboard, and Logs panels.*

## Overview

**OmniAgent** is a cross-platform (Windows + Linux) desktop application built in C++20 with Dear ImGui. It serves two roles:

1. **Agentic AI workspace** — chat, tool use, multi-step task execution, human-in-the-loop approvals, and an MCP client.
2. **Universal AI gateway/router** — one unified interface plus a local OpenAI-compatible endpoint fronting 300+ AI providers (free and paid) with smart routing and **automatic failover to the next best provider**.

## Key Features

- **300+ providers** via a data-driven JSON registry (`providers/*.json`), not hardcoded classes.
- **Multi-adapter support**: OpenAI-compatible, Anthropic, Google Gemini, Cohere, Ollama/LM Studio/llama.cpp, Azure OpenAI, AWS Bedrock (SigV4), and custom/user-defined adapters.
- **Smart routing**: priority, round-robin, lowest cost, lowest latency, free-first, and user-defined fallback "combos".
- **Automatic failover** to the next best eligible provider on timeout, 429, 401/403, 5xx, invalid model, DNS/TLS errors, and mid-stream disconnects — transparent to the client.
- **Circuit breakers**, key rotation, per-provider health (p50/p95 latency), success/failure rates, cost tracking.
- **Privacy controls**: per-provider `allow_failover_target` and `data_sensitivity`; sensitive conversations never fail over outside allowed providers.
- **Local OpenAI-compatible gateway** at `http://127.0.0.1:<port>/v1` with `/chat/completions`, `/models`, `/embeddings`, streaming, and `X-OmniAgent-*` failover headers.
- **Agent loop**: plan → tool call → observe → reflect → respond, with sandboxed file/shell/HTTP tools, calculator, clipboard, MCP stdio client, and human approval dialogs.
- **SQLite-backed history**, summarization, Markdown/JSON export.
- **ImGui UI**: dockable panels, streaming tokens, Markdown/code rendering, dark/light themes, command palette (Ctrl+K).
- **Security**: secrets never in plaintext (DPAPI/libsecret/AES-256-GCM fallback), TLS always on, secrets redacted in logs, no telemetry by default.

## Supported Providers

The provider table is auto-generated from the registry. Run:

```sh
python scripts/validate_registry.py
```

to validate all entries and print the count. See `providers/` for the 300+ registered provider/model sources.

## Build Instructions

### Prerequisites

- CMake >= 3.24
- C++20 compiler: MSVC 2022 (Windows), GCC 12+ / Clang 15+ (Linux)
- vcpkg (manifest mode)
- Git

### Windows (MSVC 2022)

```powershell
# Clone vcpkg
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# Configure and build OmniAgent
cd C:\c++\agentic_ai
cmake -S . -B build -A x64 -DCMAKE_TOOLCHAIN_FILE=C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release -j
```

### Linux (Ubuntu 22.04+, GCC 12+ / Clang 15+)

```bash
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh

cd /path/to/omniagent
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### Running

```bash
./bin/omniagent
```

On first launch, add at least one API key in the **Providers** panel, select a model, and start chatting in the **Chat** panel.

## Quick Start

1. Launch OmniAgent.
2. Open **Providers**, add an API key for a free provider (e.g., Ollama local, or a free-tier aggregator).
3. Open **Chat**, choose a model, and send a message.
4. Watch the **Failover trace** if a provider goes down — OmniAgent automatically retries on the next best provider.
5. Try the **Agent** panel to run a multi-step task with an approved tool call.

## Configuration

- `config/routing.json` — routing strategies, failover rules, backoff, cooldowns, scoring weights, combo chains, allow/deny lists.
- Providers are defined in `providers/*.json`.

See **Configuration Guide** below and `docs/architecture.md`.

## Configuration Guide (`routing.json`)

All failover and routing behavior is configurable through `config/routing.json` and the **Routing & Combos** panel:

```json
{
  "strategy": "priority",
  "max_failover_hops": 5,
  "total_request_deadline_seconds": 60,
  "backoff": { "base_ms": 250, "max_ms": 8000, "jitter_ms": 300 },
  "circuit_breaker": { "failure_threshold": 5, "cooldown_seconds": 30, "half_open_successes": 3 },
  "scoring_weights": {
    "health": 0.30, "success_rate": 0.25, "latency_p95": 0.20,
    "free_quota": 0.10, "cost": 0.10, "user_priority": 0.05
  },
  "failure_rules": {
    "retry_same_key": [ "timeout", "500", "502", "503", "504", "408" ],
    "rotate_key": [ "401", "403", "429-per-key" ],
    "failover_immediate": [ "429-provider", "402", "404", "dns", "tls", "malformed" ],
    "no_failover": [ "400", "content-policy-refusal" ]
  }
}
```

## How to Add a Provider

Providers are data-driven JSON files. Add a new file to `providers/`:

```json
{
  "id": "example-provider",
  "display_name": "Example Provider",
  "base_url": "https://api.example.com/v1",
  "auth": { "type": "bearer" },
  "api_format": "openai-compatible",
  "models_endpoint": "/models",
  "pricing_tier": "paid",
  "capabilities": [ "chat", "streaming", "tools" ],
  "allow_failover_target": true,
  "data_sensitivity": "trusted",
  "verified": false
}
```

Then run `scripts/validate_registry.py` and restart OmniAgent. You can also add a provider directly from the **Providers** panel (paste base URL + key, auto-detect models).

See `docs/adding-providers.md` for the full guide.

## Local Gateway Usage

Start the embedded OpenAI-compatible gateway (enabled in **Settings** → **Gateway**):

```bash
# List models
curl http://127.0.0.1:8765/v1/models -H "Authorization: Bearer <local-key>"

# Chat completion (OpenAI SDK compatible)
curl http://127.0.0.1:8765/v1/chat/completions -H "Authorization: Bearer <local-key>" \
  -H "Content-Type: application/json" \
  -d '{"model":"gpt-4o-mini","messages":[{"role":"user","content":"Hello"}]}'
```

Failover headers are exposed on every response: `X-OmniAgent-Provider`, `X-OmniAgent-Attempts`, `X-OmniAgent-Failover`.

## Security

See [SECURITY.md](SECURITY.md) for the secure-storage design, threat model (including cross-provider data exposure via failover), hardening measures, and disclosure policy.

## Roadmap

- v0.1.0: Core router + failover, OpenAI-compatible gateway, ImGui UI, 300+ providers
- v0.2.0: Agent loop, built-in tools, MCP client
- v0.3.0: Conversation memory/summarization, usage dashboard (ImPlot)
- v0.4.0: Provider import/export from UI, combo chains, advanced scoring

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). We welcome provider registry contributions, adapter improvements, and bug reports.

## License

[MIT](LICENSE)
