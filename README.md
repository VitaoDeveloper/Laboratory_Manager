# Lab Manager

Dashboard desktop (C++/Qt6) para gerenciar computadores de um laboratório:
crie salas com a quantidade de computadores que quiser, e marque cada um
com nome, status e etiquetas/observações customizadas.

## Requisitos

- CMake >= 3.16
- Qt6 (módulos `Widgets` e `Network`)
- Compilador C++17 (GCC, Clang ou MSVC)

No Fedora:
```bash
sudo dnf install qt6-qtbase-devel cmake gcc-c++
```

## Build

```bash
mkdir build && cd build
cmake ..
cmake --build .
./LabManager
```

Multiplataforma: o mesmo CMakeLists.txt compila em Linux, Windows e
macOS, desde que o Qt6 esteja instalado no sistema (ou via Qt Creator /
qt-online-installer no Windows/macOS).

## Arquitetura

Segue Clean Architecture no que for relevante para um app desktop:

- `Computer.h` / `Room.h` — modelos de domínio, sem dependência de UI ou de rede.
- `IComputerRepository.h` — porta (interface) de persistência.
- `JsonComputerRepository` — adaptador atual: salva em JSON local
  (`QStandardPaths::AppDataLocation`). Funciona como stand-in enquanto
  a API não está integrada.
- `MainWindow`, `ComputerWidget`, `NewRoomDialog`, `EditComputerDialog` — camada de UI (Qt Widgets), depende apenas de `IComputerRepository`, nunca da implementação concreta.

Para integrar a API NestJS no futuro: criar uma classe
`ApiComputerRepository : public IComputerRepository` usando
`QNetworkAccessManager`, e trocar a linha em `main.cpp` que instancia
`JsonComputerRepository`. Nenhum outro arquivo precisa mudar.

## Contrato de API sugerido (para quando o NestJS estiver pronto)

```
GET    /rooms                     -> Room[]
POST   /rooms                     { name, computerCount } -> Room
PUT    /rooms/:id                 { name?, computerCount? } -> Room
DELETE /rooms/:id
PUT    /rooms/:id/computers/:cid  { name?, status?, tags?, notes? } -> Computer
```

```jsonc
// Room
{
  "id": "uuid",
  "name": "Laboratório 1",
  "computers": [/* Computer[] */]
}

// Computer
{
  "id": "uuid",
  "position": 0,
  "name": "PC-01",
  "status": "free" | "in_use" | "maintenance" | "offline",
  "tags": ["sem mouse", "reservado"],
  "notes": "texto livre"
}
```

## Funcionalidades atuais

- Criar sala definindo nome e quantidade de computadores.
- Reconfigurar sala (renomear e/ou mudar a quantidade — PCs existentes
  são preservados, novos são adicionados no final).
- Excluir sala.
- Grid do dashboard: cada computador é um card colorido por status
  (verde = livre, vermelho = ocupado, amarelo = manutenção, cinza = offline).
- Clicar em um computador abre um diálogo para editar nome, status,
  etiquetas customizadas (separadas por vírgula) e observações livres.
- Persistência local automática em JSON a cada alteração.

## Próximos passos sugeridos

- Implementar `ApiComputerRepository` apontando para sua API NestJS + PostgreSQL.
- Adicionar autenticação, se o app for multiusuário.
- Adicionar filtro/busca no dashboard por status ou etiqueta.
