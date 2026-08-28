# lab-C-domain

Laboratório em **C** para consulta de informações DNS e WHOIS de domínios.

Conversão do projeto [lab-dotnet-domain](https://github.com/lbulegon/lab-dotnet-domain) para C puro, com foco em sockets, `getaddrinfo`, cache em arquivo e servidor HTTP mínimo.

## O que faz

Recebe um domínio (ex.: `example.com`) e retorna:

- Registro A (IP) via `getaddrinfo`
- WHOIS via socket TCP (porta 43)
- Cache em arquivo respeitando TTL
- API REST + UI estática

## Equivalência .NET → C

| .NET (lab-dotnet-domain) | C (lab-C-domain) |
|--------------------------|------------------|
| ASP.NET Core MVC | Servidor HTTP em sockets |
| EF Core + MySQL | Cache em arquivo (`data/domains.cache`) |
| DnsClient | `getaddrinfo` (POSIX / Winsock) |
| WhoisClient.NET | Socket WHOIS manual |
| MSTest | Teste C (`test_validator`) |

## Stack

- C11
- CMake 3.16+
- Winsock (Windows) / BSD sockets (Linux)

## Compilar

```bash
cmake -B build
cmake --build build
```

Executável: `build/lab-c-domain` (ou `build\Debug\lab-c-domain.exe` no MSVC)

## Executar

```bash
./build/lab-c-domain
```

Acesse: http://127.0.0.1:8080

API REST: `GET /api/domain/{domainName}`

Porta customizada: `PORT=9000 ./build/lab-c-domain`

## Testes

```bash
cmake --build build --target test_validator
./build/test_validator
ctest --test-dir build
```

## Estrutura

```
lab-C-domain/
├── include/          # headers públicos
├── src/
│   ├── main.c
│   ├── http.c        # servidor HTTP mínimo
│   ├── validator.c
│   ├── dns.c
│   ├── whois.c
│   ├── cache.c
│   └── domain_service.c
├── public/           # UI
├── tests/
└── data/
```

## Notas de implementação

- `getaddrinfo` não expõe TTL real — o lab usa TTL conservador (300s), documentado no código.
- Cache em arquivo (sem SQLite) para manter o repositório leve e portável.
- NS records não implementados nesta versão (retorno `nameServers: []`).

## Série de labs

| Repositório | Linguagem |
|-------------|-----------|
| [lab-dotnet-domain](https://github.com/lbulegon/lab-dotnet-domain) | C# / .NET |
| [lab-java-domain](https://github.com/lbulegon/lab-java-domain) | Java |
| [lab-node-domain](https://github.com/lbulegon/lab-node-domain) | Node.js |
| [lab-python-domain](https://github.com/lbulegon/lab-python-domain) | Python |
| **lab-C-domain** | C |

## Licença

MIT — uso pessoal / laboratório novaxis Labs.
