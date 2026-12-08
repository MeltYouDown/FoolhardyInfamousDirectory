# FoolhardyInfamousDirectory · 天气传感器日志生成器

> 用 C 随机生成一批「城市 / 街区 / 时间 / 天气 / 风速 / 湿度 / 温度 / 紫外线」格式的传感器日志，用于喂给后续的解析程序。

## 简介

这是法国计算机课程里「文本日志解析」练习配套的**数据生成器**：
程序循环 99 次，每次随机挑一个城市、街区、月份、时间与天气，拼成一行固定格式的记录写进标准输出；
另外有 1% 的概率模拟传感器故障，往**标准错误**输出一条 `:ERREUR ...` 记录。

用 `srand(3)` 固定随机种子，所以**每次运行输出都完全一样**，方便当作固定测试数据使用。

## 输出格式

成功记录（写 stdout）：

```text
ville:quartier:jour:mois:heuresminutes:temps:vent:humidite:temperature:uv
```

示例：

```text
Argenteuil:Nord-Est:19:fevrier:0h0mn:brouillard:1:64:-2:4
Cergy:Sud:2:juillet:10h21mn:neige:115:42:18:3
```

故障记录（写 stderr，前缀与上一条共用同一时间地点）：

```text
Cergy:Sud:2:juillet:10h21mn:ERREUR DE MESURE
```

> 上面这条只是格式示例：用固定的 `srand(3)` 时实测输出 99 条正常记录、0 条故障记录；
> 想看到故障记录可以把种子改成 `srand(time(NULL))` 后多跑几次（概率 1/100）。

| 字段 | 取值范围 |
| --- | --- |
| 城市 `ville` | Cergy / Argenteuil / Herblay / Eragny / Andresy / Acheres / Neuville / Pontoise |
| 街区 `quartier` | Nord / Sud / Est / Ouest / Nord-Est / Nord-Ouest / Sud-Est / Sud-Ouest / Centre |
| 天气 `temps` | pluie fine / averse / neige / couvert / orage / brouillard / eclaircie |
| 故障 `erreur` | DE CONNEXION / DE CALCUL / DE MESURE / INCONNUE / DE PARAMETRAGE |
| 风 / 湿度 / 温度 / UV | `0..199` / `0..99` / `-20..19` / `0..4` |

## 如何编译运行

仓库自带 Replit 模板生成的 Makefile（默认 `clang`）：

```bash
make          # 生成 ./main
./main        # 全部记录打到 stdout，故障记录打到 stderr
```

没有 `clang` 时用 gcc：

```bash
make CC=gcc
# 或直接编译
gcc main.c -o main && ./main

# 只看正常记录 / 只看故障记录
./main 2>/dev/null | head        # Linux / macOS / WSL
./main 2>&1 >/dev/null           # Linux / macOS / WSL
main.exe 2>nul                   # Windows cmd
```

> 代码用了 POSIX 的 `<unistd.h>`、`bzero()`、`random()`、`write()`：
> Linux / macOS 直接可用；Windows 需要 MinGW / MSYS2 或 WSL，MSVC 编译不过。

## 项目结构

```text
FoolhardyInfamousDirectory/
├── main.c      # 全部逻辑（数组字面量 + 随机生成 + write 输出）
├── Makefile    # Replit 模板：all / main-debug / clean
├── .replit     # Replit 运行与调试（gdb / ccls）配置
└── replit.nix  # Replit 的 Nix 依赖声明
```

## 已知问题（保留原样）

- `mois[]` 只有 11 项且**漏掉了 `juin`（六月）**，配合 `random() % 11` 使用，六月永远不会出现
- 直接用 `write(1, ...)` / `write(2, ...)` 而不检查返回值，`sprintf` 也未限制长度（`MAXBUFFER = 80` 够用但没有保护）
- `bzero()` 已从 POSIX 2008 起被标记为遗留接口，可换成 `memset(buffer, 0, MAXBUFFER)`
- 为了方便复现固定用了 `srand(3)`，想要真随机请改成 `srand(time(NULL))`
- 语句 `char * erreur [] = {..., "DE PARAMETRAGE", }` 末尾多了个逗号（合法，但风格不一致）

## 相关链接

- GitHub 仓库：<https://github.com/MeltYouDown/FoolhardyInfamousDirectory>

## 许可证

本项目使用 [MIT 许可证](./LICENSE)。
