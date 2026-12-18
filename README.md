# pokefirered-jp

日版《宝可梦 火红／叶绿》初版（Rev 0）的匹配反编译工程。两个版本共用 C 源码，分别以自己的日版原始镜像为校验目标。

Early matching decompilation for Japanese FireRed (BPRJ) and LeafGreen (BPGJ), revision 0. A matching local cartridge dump is required for each target. No ROMs or extracted game assets are distributed.

## 目前能做什么

目前已还原 **125 个函数**。两版各有 **16,300 字节** 来自 C 编译段（含对齐与常量），其余 **16,760,916 字节** 来自本地原版。两版已在本地逐字节重建。整份镜像一致只验证构建结果，不能据此推算游戏逻辑还原比例。

| 文件 | ROM 文件偏移，左闭右开 | 函数数 | 范围 |
| --- | --- | ---: | --- |
| [arena_init.c](src/arena_init.c) | 0x292C–0x295C | 2 | 初始化空闲块和堆链表 |
| [heap.c](src/heap.c) | 0x2B80–0x2C1C | 6 | 堆接口和遍历，底层分配、释放与检查仍用原版 |
| [text_init.c](src/text_init.c) | 0x2C1C–0x2C28 | 1 | 设置字体表指针 |
| [text_printer.c](src/text_printer.c) | 0x2C28–0x3AEC | 13 | 打印队列、颜色查表和字形绘制 |
| [window.c](src/window.c) | 0x3AEC–0x4A2C | 21 | 窗口管理，含原版空函数 |
| [blit.c](src/blit.c) | 0x4A2C–0x5000 | 5 | 位图绘制 |
| [window_8bpp.c](src/window_8bpp.c) | 0x5000–0x5348 | 7 | 8 位窗口，含原版空函数 |
| [text.c](src/text.c) | 0x5348–0x668C | 38 | 渲染、等待、测宽、光标、按键图标与日文字形解压 |
| [name_fields.c](src/name_fields.c) | 0x8870–0x8900 | 3 | 日版昵称和玩家名的 5 字节上限及终止符 |
| [string.c](src/string.c) | 0x8900–0x89F4 | 7 | 原生字符串复制、追加、长度、比较 |
| [expand.c](src/expand.c) | 0x8B48–0x8C34 | 1 | FD 递归占位符展开、FC 控制参数复制 |
| [placeholders.c](src/placeholders.c) | 0x8C94–0x8E00 | 17 | 玩家名、称呼、劲敌名、版本分支、填充 |
| [dynamic_slots.c](src/dynamic_slots.c) | 火红 0x13D3D4–0x13D468，叶绿 0x13D3AC–0x13D440 | 4 | F7 动态变量的重置、赋值、替换和读取 |

### 从汉化记录定位原版函数

- 早期汉化曾追踪劲敌名的默认值。两版在 `0x08008CE4` 检查第一存档块偏移 `0x3A4C` 的首字节。仅当它为 `FF` 时，才按第二存档块偏移 8 的性别值选择默认文本。两版各自保留 14 个原生分派入口及原始字符串。
- 电脑操作问句的调查给出了动态表地址 `0x0203F2C0`。原版普通对白递归展开 `FD`，动态模板单次替换 `F7`。两种解析规则必须分开测试。动态表的 8 个槽从 0 开始编号。原版仅在赋值时检查编号，读取要求输入有效。原版函数没有输出容量参数，调用方要保证空间足够并避免递归环。
- 这些函数复现日版行为，不包含汉化版的中文显示或长名称处理。测试使用合成数据，不读取用户存档。

本工程与[中文本地化工具](https://github.com/chr5122/frlg-jp-cn)独立。只接受下表中的日文原版，暂不生成汉化版或修改版。

## 无 ROM 测试

装好 Make、Python 3.9+ 和本机 C 编译器后，在项目根目录执行 `make test`。GitHub Actions 只做这组测试，使用合成数据，覆盖输入检查、布局分区、错误定位、字符串与打印器行为、字形解压和跨图块绘制。

## 本地重建

1. 安装 GNU Make、Python 3.9+、GNU Arm Embedded 工具链（`arm-none-eabi-gcc`、`as`、`ld`、`objcopy`，均带 `arm-none-eabi-` 前缀）。现代 GCC 只负责预处理。
2. 准备 [pret/agbcc](https://github.com/pret/agbcc) 的 Thumb 编译器。首版验证使用提交 `da598c1d918402c42c0c0d7128ba14567f3175e9` 的 `agbcc`。按该工程说明构建后，将可执行文件放入 PATH，或设置下方的 AGBCC 路径。
3. 自备对应版本的原始镜像，可只构建一个版本。默认路径及 SHA-256 如下。

| 默认输入 | 代码 | SHA-256 |
| --- | --- | --- |
| baseroms/firered.gba | BPRJ | `1e4af44b0c75cc8649bfb8649dc4ae5850bf5358bd6b9cd0bf779c99f9db1486` |
| baseroms/leafgreen.gba | BPGJ | `2957b392dc09fc8df45a660af5493368d7bd378d299862f4cc115998e9da0bf2` |

```sh
make firered
make leafgreen
# 或同时构建两版
make -j2 all
```

也可以让原始文件留在原处。按需在本机创建已被 Git 忽略的 `local.mk`，或通过命令行传参。

```make
AGBCC := /path/to/agbcc
FR_ROM := /path/to/firered.gba
LG_ROM := /path/to/leafgreen.gba
```

输出位于 `build/firered/` 和 `build/leafgreen/`。每个目录含本地镜像、带符号的 ELF、链接映射和 `match.json`。输入仅读取，编译或校验出错时保留上一次成功的产物，请以本次命令的退出状态为准。

## 如何贡献

1. 在 [tools/layout.py](tools/layout.py) 中核对两个版本的文件偏移。同址单元登记在 `UNITS`，异址单元分别登记在 `TARGET_UNITS`，不能假设全局固定偏移。
2. 将可验证的函数组写入 `src/`，登记范围并移除已经还原的导入符号。符号和类型按观察到的行为命名，允许后续修正。
3. 运行 `make test` 和两个版本的构建。编译段从原版提取范围中排除，链接器检查各段大小，最后核对每个编译段和整个文件。差异会显示 ROM 文件偏移。
4. 提交源码、测试和核对结果。请勿提交 ROM、存档、字库、提取物、构建产物或私人路径。未验证的版本请明确标注。

[第一轮文本引擎记录](GEMINI_HANDOFF_TEXT_01.md)列出 46 个新增函数。[第二轮记录](GEMINI_HANDOFF_TEXT_02.md)补齐测宽、粗体和光标等逻辑。先前标为 ClearTextSpan 的空函数现归入窗口模块。任何进度统计都要区分 C 编译、汇编和原版保留区。

## 来源与范围

日版文本引擎工作参考了 [pret/pokefirered](https://github.com/pret/pokefirered/tree/c75f352304d529f6ba92d4f74b9cf8b5c3810788) 的英文版反编译成果，部分函数和宏与其 [text.c](https://github.com/pret/pokefirered/blob/c75f352304d529f6ba92d4f74b9cf8b5c3810788/src/text.c) 及 [text_printer.c](https://github.com/pret/pokefirered/blob/c75f352304d529f6ba92d4f74b9cf8b5c3810788/src/text_printer.c) 相同。感谢 pret 及贡献者。日版的结构布局、控制码行为、字形入口和链接地址按 BPRJ、BPGJ 原版验证。本仓库的 MIT 许可范围限于自有构建工具、测试与文档，不覆盖还原的游戏代码和第三方成果。

本项目为非官方研究工程，与任天堂、Game Freak 和 The Pokémon Company 无隶属关系。仓库不附带原游戏素材或第三方工具链。构建工具、测试和文档的授权见 [LICENSE](LICENSE)。
