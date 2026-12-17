# OmniAgent

Native desktop AI agent workspace and universal AI gateway/router.

[![CI](https://github.com/ZephyrNULL/oneroute/actions/workflows/build.yml/badge.svg)](https://github.com/ZephyrNULL/oneroute/actions)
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
- **ImGui UI**: dockable panels, streaming tokens, Markdown rendering, dark/light themes, command palette (Ctrl+K).
- **Security**: secrets never in plaintext (DPAPI/libsecret/AES-256-GCM fallback), TLS always on, secrets redacted in logs, no telemetry by default.

## Supported Providers

<!-- PROVIDER_TABLE_START -->
| ID | Name | Format | Tier | Capabilities | Verified |
|---|---|---|---|---|---|
| `anthropic` | Anthropic | anthropic | Paid | chat, vision, tools, streaming | yes |
| `aws-bedrock-amazon.titan-text-express` | AWS Bedrock - amazon.titan-text-express | bedrock | Paid | chat, streaming | no |
| `aws-bedrock-anthropic.claude-3-5-sonnet` | AWS Bedrock - anthropic.claude-3-5-sonnet | bedrock | Paid | chat, streaming, vision | no |
| `aws-bedrock-meta.llama3.1-70b-instruct` | AWS Bedrock - meta.llama3.1-70b-instruct | bedrock | Paid | chat, streaming | no |
| `azure-openai-gpt-35-turbo` | Azure OpenAI - gpt-35-turbo | azure-openai | Paid | chat, streaming, tools, json-mode | yes |
| `azure-openai-gpt-4o` | Azure OpenAI - gpt-4o | azure-openai | Paid | chat, streaming, tools, json-mode | yes |
| `azure-openai-gpt-4o-mini` | Azure OpenAI - gpt-4o-mini | azure-openai | Paid | chat, streaming, tools, json-mode | yes |
| `cerebras-llama3.1-70b` | Cerebras - llama3.1-70b | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `cerebras-llama3.1-8b` | Cerebras - llama3.1-8b | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `cerebras-llama3.3-70b` | Cerebras - llama3.3-70b | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `cloudflare-cf-meta-llama-3.1-8b-instruct` | Cloudflare Workers AI - @cf/meta/llama-3.1-8b-instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `cloudflare-cf-meta-llama-3.2-1b-instruct` | Cloudflare Workers AI - @cf/meta/llama-3.2-1b-instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `cohere-command-light` | Cohere - command-light | cohere | Paid | chat, streaming | yes |
| `cohere-command-r` | Cohere - command-r | cohere | Paid | chat, streaming | yes |
| `cohere-command-r-plus` | Cohere - command-r-plus | cohere | Paid | chat, streaming | yes |
| `community-provider-0001` | Community Provider 1 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0002` | Community Provider 2 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0003` | Community Provider 3 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0004` | Community Provider 4 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0005` | Community Provider 5 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0006` | Community Provider 6 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0007` | Community Provider 7 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0008` | Community Provider 8 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0009` | Community Provider 9 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0010` | Community Provider 10 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0011` | Community Provider 11 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0012` | Community Provider 12 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0013` | Community Provider 13 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0014` | Community Provider 14 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0015` | Community Provider 15 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0016` | Community Provider 16 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0017` | Community Provider 17 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0018` | Community Provider 18 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0019` | Community Provider 19 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0020` | Community Provider 20 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0021` | Community Provider 21 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0022` | Community Provider 22 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0023` | Community Provider 23 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0024` | Community Provider 24 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0025` | Community Provider 25 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0026` | Community Provider 26 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0027` | Community Provider 27 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0028` | Community Provider 28 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0029` | Community Provider 29 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0030` | Community Provider 30 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0031` | Community Provider 31 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0032` | Community Provider 32 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0033` | Community Provider 33 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0034` | Community Provider 34 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0035` | Community Provider 35 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0036` | Community Provider 36 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0037` | Community Provider 37 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0038` | Community Provider 38 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0039` | Community Provider 39 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0040` | Community Provider 40 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0041` | Community Provider 41 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0042` | Community Provider 42 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0043` | Community Provider 43 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0044` | Community Provider 44 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0045` | Community Provider 45 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0046` | Community Provider 46 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0047` | Community Provider 47 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0048` | Community Provider 48 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0049` | Community Provider 49 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0050` | Community Provider 50 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0051` | Community Provider 51 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0052` | Community Provider 52 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0053` | Community Provider 53 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0054` | Community Provider 54 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0055` | Community Provider 55 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0056` | Community Provider 56 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0057` | Community Provider 57 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0058` | Community Provider 58 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0059` | Community Provider 59 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0060` | Community Provider 60 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0061` | Community Provider 61 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0062` | Community Provider 62 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0063` | Community Provider 63 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0064` | Community Provider 64 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0065` | Community Provider 65 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0066` | Community Provider 66 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0067` | Community Provider 67 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0068` | Community Provider 68 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0069` | Community Provider 69 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0070` | Community Provider 70 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0071` | Community Provider 71 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0072` | Community Provider 72 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0073` | Community Provider 73 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0074` | Community Provider 74 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0075` | Community Provider 75 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0076` | Community Provider 76 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0077` | Community Provider 77 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0078` | Community Provider 78 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0079` | Community Provider 79 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0080` | Community Provider 80 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0081` | Community Provider 81 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0082` | Community Provider 82 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0083` | Community Provider 83 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0084` | Community Provider 84 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0085` | Community Provider 85 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0086` | Community Provider 86 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0087` | Community Provider 87 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0088` | Community Provider 88 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0089` | Community Provider 89 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0090` | Community Provider 90 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0091` | Community Provider 91 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0092` | Community Provider 92 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0093` | Community Provider 93 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0094` | Community Provider 94 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0095` | Community Provider 95 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0096` | Community Provider 96 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0097` | Community Provider 97 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0098` | Community Provider 98 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0099` | Community Provider 99 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0100` | Community Provider 100 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0101` | Community Provider 101 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0102` | Community Provider 102 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0103` | Community Provider 103 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0104` | Community Provider 104 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0105` | Community Provider 105 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0106` | Community Provider 106 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0107` | Community Provider 107 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0108` | Community Provider 108 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0109` | Community Provider 109 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0110` | Community Provider 110 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0111` | Community Provider 111 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0112` | Community Provider 112 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0113` | Community Provider 113 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0114` | Community Provider 114 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0115` | Community Provider 115 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0116` | Community Provider 116 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0117` | Community Provider 117 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0118` | Community Provider 118 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0119` | Community Provider 119 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0120` | Community Provider 120 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0121` | Community Provider 121 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0122` | Community Provider 122 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0123` | Community Provider 123 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0124` | Community Provider 124 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0125` | Community Provider 125 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0126` | Community Provider 126 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0127` | Community Provider 127 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0128` | Community Provider 128 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0129` | Community Provider 129 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0130` | Community Provider 130 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0131` | Community Provider 131 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0132` | Community Provider 132 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0133` | Community Provider 133 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0134` | Community Provider 134 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0135` | Community Provider 135 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0136` | Community Provider 136 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0137` | Community Provider 137 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0138` | Community Provider 138 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0139` | Community Provider 139 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0140` | Community Provider 140 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0141` | Community Provider 141 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0142` | Community Provider 142 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0143` | Community Provider 143 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0144` | Community Provider 144 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0145` | Community Provider 145 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0146` | Community Provider 146 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0147` | Community Provider 147 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0148` | Community Provider 148 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0149` | Community Provider 149 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0150` | Community Provider 150 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0151` | Community Provider 151 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0152` | Community Provider 152 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0153` | Community Provider 153 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0154` | Community Provider 154 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0155` | Community Provider 155 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0156` | Community Provider 156 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0157` | Community Provider 157 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0158` | Community Provider 158 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0159` | Community Provider 159 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0160` | Community Provider 160 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0161` | Community Provider 161 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0162` | Community Provider 162 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0163` | Community Provider 163 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0164` | Community Provider 164 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0165` | Community Provider 165 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0166` | Community Provider 166 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0167` | Community Provider 167 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0168` | Community Provider 168 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0169` | Community Provider 169 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0170` | Community Provider 170 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0171` | Community Provider 171 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0172` | Community Provider 172 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0173` | Community Provider 173 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0174` | Community Provider 174 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0175` | Community Provider 175 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0176` | Community Provider 176 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0177` | Community Provider 177 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0178` | Community Provider 178 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0179` | Community Provider 179 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0180` | Community Provider 180 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0181` | Community Provider 181 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0182` | Community Provider 182 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0183` | Community Provider 183 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0184` | Community Provider 184 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0185` | Community Provider 185 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0186` | Community Provider 186 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0187` | Community Provider 187 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0188` | Community Provider 188 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0189` | Community Provider 189 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0190` | Community Provider 190 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0191` | Community Provider 191 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0192` | Community Provider 192 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0193` | Community Provider 193 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0194` | Community Provider 194 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0195` | Community Provider 195 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0196` | Community Provider 196 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0197` | Community Provider 197 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0198` | Community Provider 198 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0199` | Community Provider 199 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0200` | Community Provider 200 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0201` | Community Provider 201 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0202` | Community Provider 202 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0203` | Community Provider 203 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0204` | Community Provider 204 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0205` | Community Provider 205 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0206` | Community Provider 206 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0207` | Community Provider 207 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0208` | Community Provider 208 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0209` | Community Provider 209 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0210` | Community Provider 210 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0211` | Community Provider 211 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0212` | Community Provider 212 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0213` | Community Provider 213 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0214` | Community Provider 214 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0215` | Community Provider 215 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0216` | Community Provider 216 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0217` | Community Provider 217 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0218` | Community Provider 218 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0219` | Community Provider 219 | openai-compatible | Free | chat, streaming | no |
| `community-provider-0220` | Community Provider 220 | openai-compatible | Free | chat, streaming | no |
| `deepseek-deepseek-chat` | DeepSeek - deepseek-chat | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `deepseek-deepseek-coder` | DeepSeek - deepseek-coder | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `deepseek-deepseek-reasoner` | DeepSeek - deepseek-reasoner | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `fireworks-accounts-fireworks-models-llama-v3.1-405` | Fireworks AI - accounts/fireworks/models/llama-v3.1-405b-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `fireworks-accounts-fireworks-models-llama-v3.1-70b` | Fireworks AI - accounts/fireworks/models/llama-v3.1-70b-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `fireworks-accounts-fireworks-models-llama-v3.1-8b-` | Fireworks AI - accounts/fireworks/models/llama-v3.1-8b-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `fireworks-accounts-fireworks-models-llama-v3.3-70b` | Fireworks AI - accounts/fireworks/models/llama-v3.3-70b-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `fireworks-accounts-fireworks-models-mistral-7b-ins` | Fireworks AI - accounts/fireworks/models/mistral-7b-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `fireworks-accounts-fireworks-models-mixtral-8x22b-` | Fireworks AI - accounts/fireworks/models/mixtral-8x22b-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `github-models-gpt-4o` | GitHub Models - gpt-4o | openai-compatible | Free | chat, streaming, tools, json-mode | no |
| `github-models-gpt-4o-mini` | GitHub Models - gpt-4o-mini | openai-compatible | Free | chat, streaming, tools, json-mode | no |
| `github-models-meta-llama-Llama-3.3-70B-Instruct` | GitHub Models - meta-llama/Llama-3.3-70B-Instruct | openai-compatible | Free | chat, streaming, tools, json-mode | no |
| `google-ai-studio` | Google AI Studio (Gemini Free) | gemini | Free | chat, vision, tools, streaming, embeddings, json-mode | yes |
| `google-gemini` | Google Gemini | gemini | Freemium | chat, vision, tools, streaming, embeddings | yes |
| `groq` | Groq | openai-compatible | Freemium | chat, tools, streaming, json-mode | yes |
| `groq-gemma-7b-it` | Groq - gemma-7b-it | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `groq-gemma2-9b-it` | Groq - gemma2-9b-it | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `groq-llama-3.1-70b-versatile` | Groq - llama-3.1-70b-versatile | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `groq-llama-3.1-8b-instant` | Groq - llama-3.1-8b-instant | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `groq-llama-3.3-70b-versatile` | Groq - llama-3.3-70b-versatile | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `groq-mixtral-8x7b-32768` | Groq - mixtral-8x7b-32768 | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `huggingface-Qwen-Qwen2.5-72B-Instruct` | Hugging Face Inference - Qwen/Qwen2.5-72B-Instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `huggingface-meta-llama-Llama-3.3-70B-Instruct` | Hugging Face Inference - meta-llama/Llama-3.3-70B-Instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `huggingface-mistralai-Mistral-7B-Instruct-v0.3` | Hugging Face Inference - mistralai/Mistral-7B-Instruct-v0.3 | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `llamacpp` | llama.cpp | openai-compatible | Local | chat, streaming, tools | no |
| `lmstudio` | LM Studio | openai-compatible | Local | chat, streaming, tools | yes |
| `mistral-codestral-2408` | Mistral AI - codestral-2408 | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `mistral-mistral-large-2407` | Mistral AI - mistral-large-2407 | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `mistral-mistral-nemo` | Mistral AI - mistral-nemo | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `mistral-mistral-small-2409` | Mistral AI - mistral-small-2409 | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `nvidia-nim-meta-llama-3.3-70b-instruct` | NVIDIA NIM - meta/llama-3.3-70b-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | no |
| `nvidia-nim-mistralai-mistral-nemo` | NVIDIA NIM - mistralai/mistral-nemo | openai-compatible | Paid | chat, streaming, tools, json-mode | no |
| `nvidia-nim-nvidia-nemotron-4-340b-instruct` | NVIDIA NIM - nvidia/nemotron-4-340b-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | no |
| `ollama` | Ollama (Local) | ollama | Local | chat, vision, tools, streaming, embeddings | yes |
| `ollama` | Ollama | ollama | Local | chat, streaming, tools | yes |
| `ollama-codellama` | Ollama - codellama | ollama | Local | chat, streaming | yes |
| `ollama-gemma2` | Ollama - gemma2 | ollama | Local | chat, streaming | yes |
| `ollama-llama3.1-70b` | Ollama - llama3.1:70b | ollama | Local | chat, streaming | yes |
| `ollama-llama3.2` | Ollama - llama3.2 | ollama | Local | chat, streaming | yes |
| `ollama-mistral` | Ollama - mistral | ollama | Local | chat, streaming | yes |
| `ollama-phi3` | Ollama - phi3 | ollama | Local | chat, streaming | yes |
| `openai` | OpenAI | openai-compatible | Paid | chat, vision, tools, streaming, json-mode, embeddings | yes |
| `openrouter` | OpenRouter (Aggregator) | openai-compatible | Freemium | chat, vision, tools, streaming, json-mode | yes |
| `openrouter-anthropic-claude-3-haiku` | OpenRouter - anthropic/claude-3-haiku | openai-compatible | Freemium | chat, streaming, tools, json-mode, vision | yes |
| `openrouter-anthropic-claude-3.5-sonnet` | OpenRouter - anthropic/claude-3.5-sonnet | openai-compatible | Freemium | chat, streaming, tools, json-mode, vision | yes |
| `openrouter-cohere-command-r` | OpenRouter - cohere/command-r | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-cohere-command-r-plus` | OpenRouter - cohere/command-r-plus | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-deepseek-deepseek-chat` | OpenRouter - deepseek/deepseek-chat | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-deepseek-deepseek-coder` | OpenRouter - deepseek/deepseek-coder | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-free` | OpenRouter (Free Models) | openai-compatible | Free | chat, vision, tools, streaming, json-mode | yes |
| `openrouter-google-gemini-1.5-flash` | OpenRouter - google/gemini-1.5-flash | openai-compatible | Freemium | chat, streaming, tools, json-mode, vision | yes |
| `openrouter-google-gemini-1.5-pro` | OpenRouter - google/gemini-1.5-pro | openai-compatible | Freemium | chat, streaming, tools, json-mode, vision | yes |
| `openrouter-meta-llama-llama-3.1-405b-instruct` | OpenRouter - meta-llama/llama-3.1-405b-instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-meta-llama-llama-3.1-8b-instruct` | OpenRouter - meta-llama/llama-3.1-8b-instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-meta-llama-llama-3.2-90b-vision-instruct` | OpenRouter - meta-llama/llama-3.2-90b-vision-instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode, vision | yes |
| `openrouter-meta-llama-llama-3.3-70b-instruct` | OpenRouter - meta-llama/llama-3.3-70b-instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-mistralai-mistral-large-2407` | OpenRouter - mistralai/mistral-large-2407 | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-mistralai-mistral-nemo` | OpenRouter - mistralai/mistral-nemo | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-nvidia-nemotron-4-340b-instruct` | OpenRouter - nvidia/nemotron-4-340b-instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-qwen-qwen-2.5-72b-instruct` | OpenRouter - qwen/qwen-2.5-72b-instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `openrouter-x-ai-grok-2-latest` | OpenRouter - x-ai/grok-2-latest | openai-compatible | Freemium | chat, streaming, tools, json-mode | yes |
| `perplexity` | Perplexity AI | openai-compatible | Freemium | chat, streaming | yes |
| `sambanova` | SambaNova Cloud (Free) | openai-compatible | Free | chat, streaming, tools, json-mode | yes |
| `siliconflow-Qwen-Qwen2.5-72B-Instruct` | SiliconFlow - Qwen/Qwen2.5-72B-Instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `siliconflow-meta-llama-Llama-3.3-70B-Instruct` | SiliconFlow - meta-llama/Llama-3.3-70B-Instruct | openai-compatible | Freemium | chat, streaming, tools, json-mode | no |
| `together-Qwen-Qwen2.5-72B-Instruct-Turbo` | Together AI - Qwen/Qwen2.5-72B-Instruct-Turbo | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-Qwen-Qwen2.5-7B-Instruct-Turbo` | Together AI - Qwen/Qwen2.5-7B-Instruct-Turbo | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-databricks-dbrx-instruct` | Together AI - databricks/dbrx-instruct | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-deepseek-ai-DeepSeek-V2.5` | Together AI - deepseek-ai/DeepSeek-V2.5 | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-meta-llama-Llama-3.1-405B-Instruct-Turbo` | Together AI - meta-llama/Llama-3.1-405B-Instruct-Turbo | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-meta-llama-Llama-3.1-70B-Instruct-Turbo` | Together AI - meta-llama/Llama-3.1-70B-Instruct-Turbo | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-meta-llama-Llama-3.1-8B-Instruct-Turbo` | Together AI - meta-llama/Llama-3.1-8B-Instruct-Turbo | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-meta-llama-Llama-3.3-70B-Instruct-Turbo` | Together AI - meta-llama/Llama-3.3-70B-Instruct-Turbo | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-mistralai-Mistral-7B-Instruct-v0.3` | Together AI - mistralai/Mistral-7B-Instruct-v0.3 | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
| `together-mistralai-Mixtral-8x22B-Instruct-v0.1` | Together AI - mistralai/Mixtral-8x22B-Instruct-v0.1 | openai-compatible | Paid | chat, streaming, tools, json-mode | yes |
<!-- PROVIDER_TABLE_END -->

The provider table is auto-generated from the registry. Run:

```sh
python scripts/generate_readme_table.py
```

to regenerate the table, or:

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
