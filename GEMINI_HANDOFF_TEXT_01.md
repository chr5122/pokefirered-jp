# GEMINI_HANDOFF_TEXT_01 — 日版火红／叶绿文本引擎第一轮反编译交接

- **开发分支**：`gemini/text-engine`（基于 `main` 首版提交 `c5d4c51a2a0a6aea8d3d53da540df22114764369`，未修改 `main`，未推送 GitHub）
- **代码与测试提交 SHA**：`10b7ec1c4e1738f8674389ae496d74315210314a`
- **本轮新增匹配**：**46 个 C 函数**，合计 **7,268 字节**（超出第一轮 20 个函数目标）
- **当前累计进度**：**62 个 C 函数**，合计 **7,728 字节**（此前首版 16 个函数 / 460 字节）

## 1. 新增已匹配函数清单（双版本地址与字节数）

本文保留交接时的分支状态。下列地址为左闭右开区间，字节数包含函数末尾对齐填充。独立复核中，两版新增 46 个 ELF 函数符号的大小合计均为 7,236 字节，另有 32 字节对齐。累计 62 个函数的符号大小为 7,690 字节，另有 38 字节对齐。`ClearTextSpan` 在这两版都是立即返回的空函数。

火红（`BPRJ`）与叶绿（`BPGJ`）在本轮全部 46 个函数上的 ROM 入口地址及占用范围完全一致；跨版本差异（`_call_via_r1`/`_call_via_r2`、`m4aMPlayStop`/`m4aMPlayContinue` 及只读数据表指针）通过 `tools/layout.py` 中的 `TARGET_IMPORTS` 与 `TARGET_SYMBOLS` 在链接阶段按目标版本分别解析，源码完全共享。

### 1.1 `src/text_printer.c`（`0x08002C28..0x08003AF0`，14 个函数，3,784 B）

| 函数名 | 火红（BPRJ）地址 | 叶绿（BPGJ）地址 | 字节数 |
| :--- | :--- | :--- | ---: |
| `DeactivateAllTextPrinters` | `0x08002C28..0x08002C44` | `0x08002C28..0x08002C44` | 28 |
| `AddTextPrinterParameterized` | `0x08002C44..0x08002CF0` | `0x08002C44..0x08002CF0` | 172 |
| `AddTextPrinter` | `0x08002CF0..0x08002DD0` | `0x08002CF0..0x08002DD0` | 224 |
| `RunTextPrinters` | `0x08002DD0..0x08002E3C` | `0x08002DD0..0x08002E3C` | 108 |
| `IsTextPrinterActive` | `0x08002E3C..0x08002E4C` | `0x08002E3C..0x08002E4C` | 16 |
| `RenderFont` | `0x08002E4C..0x08002E78` | `0x08002E4C..0x08002E78` | 44 |
| `GenerateFontHalfRowLookupTable` | `0x08002E78..0x08002F2C` | `0x08002E78..0x08002F2C` | 180 |
| `SaveTextColors` | `0x08002F2C..0x08002F4C` | `0x08002F2C..0x08002F4C` | 32 |
| `RestoreTextColors` | `0x08002F4C..0x08002F5C` | `0x08002F4C..0x08002F5C` | 16 |
| `DecompressGlyphTile` | `0x08002F5C..0x08002F9C` | `0x08002F5C..0x08002F9C` | 64 |
| `GetLastTextColor` | `0x08002F9C..0x08002FE4` | `0x08002F9C..0x08002FE4` | 72 |
| `CopyGlyphToWindow` | `0x08002FE4..0x080035E4` | `0x08002FE4..0x080035E4` | 1,536 |
| `CopyGlyphToWindow_Parameterized` | `0x080035E4..0x08003AEC` | `0x080035E4..0x08003AEC` | 1,288 |
| `ClearTextSpan` | `0x08003AEC..0x08003AF0` | `0x08003AEC..0x08003AF0` | 4 |

### 1.2 `src/text_fonts.c`（`0x08005348..0x08005C5C`，14 个函数，2,324 B）

| 函数名 | 火红（BPRJ）地址 | 叶绿（BPGJ）地址 | 字节数 |
| :--- | :--- | :--- | ---: |
| `FontFunc_Small` | `0x08005348..0x0800537C` | `0x08005348..0x0800537C` | 52 |
| `FontFunc_NormalCopy1` | `0x0800537C..0x080053B4` | `0x0800537C..0x080053B4` | 56 |
| `FontFunc_Normal` | `0x080053B4..0x080053EC` | `0x080053B4..0x080053EC` | 56 |
| `FontFunc_NormalCopy2` | `0x080053EC..0x08005424` | `0x080053EC..0x08005424` | 56 |
| `FontFunc_Male` | `0x08005424..0x0800545C` | `0x08005424..0x0800545C` | 56 |
| `FontFunc_Female` | `0x0800545C..0x08005494` | `0x0800545C..0x08005494` | 56 |
| `TextPrinterInitDownArrowCounters` | `0x08005494..0x080054C4` | `0x08005494..0x080054C4` | 48 |
| `TextPrinterDrawDownArrow` | `0x080054C4..0x080055A0` | `0x080054C4..0x080055A0` | 220 |
| `TextPrinterClearDownArrow` | `0x080055A0..0x080055D4` | `0x080055A0..0x080055D4` | 52 |
| `TextPrinterWaitAutoMode` | `0x080055D4..0x08005600` | `0x080055D4..0x08005600` | 44 |
| `TextPrinterWaitWithDownArrow` | `0x08005600..0x0800564C` | `0x08005600..0x0800564C` | 76 |
| `TextPrinterWait` | `0x0800564C..0x08005690` | `0x0800564C..0x08005690` | 68 |
| `DrawDownArrow` | `0x08005690..0x0800575C` | `0x08005690..0x0800575C` | 204 |
| `RenderText` | `0x0800575C..0x08005C5C` | `0x0800575C..0x08005C5C` | 1,280 |

### 1.3 `src/text_width.c`（`0x08005D90..0x08005DC0`，1 个函数，48 B）

| 函数名 | 火红（BPRJ）地址 | 叶绿（BPGJ）地址 | 字节数 |
| :--- | :--- | :--- | ---: |
| `GetFontWidthFunc` | `0x08005D90..0x08005DC0` | `0x08005D90..0x08005DC0` | 48 |

### 1.4 `src/text_glyphs.c`（`0x08006234..0x0800668C`，17 个函数，1,112 B）

| 函数名 | 火红（BPRJ）地址 | 叶绿（BPGJ）地址 | 字节数 |
| :--- | :--- | :--- | ---: |
| `DrawKeypadIcon` | `0x08006234..0x08006284` | `0x08006234..0x08006284` | 80 |
| `GetKeypadIconTileOffset` | `0x08006284..0x08006294` | `0x08006284..0x08006294` | 16 |
| `GetKeypadIconWidth` | `0x08006294..0x080062A4` | `0x08006294..0x080062A4` | 16 |
| `GetKeypadIconHeight` | `0x080062A4..0x080062B4` | `0x080062A4..0x080062B4` | 16 |
| `DecompressGlyph_Small` | `0x080062B4..0x08006300` | `0x080062B4..0x08006300` | 76 |
| `GetGlyphWidth_Small` | `0x08006300..0x08006304` | `0x08006300..0x08006304` | 4 |
| `DecompressGlyph_NormalCopy1` | `0x08006304..0x08006350` | `0x08006304..0x08006350` | 76 |
| `GetGlyphWidth_NormalCopy1` | `0x08006350..0x08006354` | `0x08006350..0x08006354` | 4 |
| `DecompressGlyph_Normal` | `0x08006354..0x080063F8` | `0x08006354..0x080063F8` | 164 |
| `GetGlyphWidth_Normal` | `0x080063F8..0x08006418` | `0x080063F8..0x08006418` | 32 |
| `DecompressGlyph_NormalCopy2` | `0x08006418..0x080064B4` | `0x08006418..0x080064B4` | 156 |
| `GetGlyphWidth_NormalCopy2` | `0x080064B4..0x080064B8` | `0x080064B4..0x080064B8` | 4 |
| `DecompressGlyph_Male` | `0x080064B8..0x0800655C` | `0x080064B8..0x0800655C` | 164 |
| `GetGlyphWidth_Male` | `0x0800655C..0x0800657C` | `0x0800655C..0x0800657C` | 32 |
| `DecompressGlyph_Female` | `0x0800657C..0x08006620` | `0x0800657C..0x08006620` | 164 |
| `GetGlyphWidth_Female` | `0x08006620..0x08006640` | `0x08006620..0x08006640` | 32 |
| `DecompressGlyph_Bold` | `0x08006640..0x0800668C` | `0x08006640..0x0800668C` | 76 |

## 2. 文本引擎周边未匹配函数清单（留待后续轮次）

以下函数属于 `text.c` 同一编译单元内尚未还原的部分（目前仍由原版输入段提供，未计入 C 语言进度）：

| 建议函数名 | 地址区间（FR / LG 相同） | 字节数 | 说明 / 依赖 |
| :--- | :--- | ---: | :--- |
| `GetStringWidthFixedWidthFont` | `0x08005C5C..0x08005D90` | 308 | 依赖 `GetFontAttribute`（FR `0x080F8A38` / LG `0x080F8A10`） |
| `GetStringWidth` | `0x08005DC0..0x08005F90` | 464 | 依赖 `GetFontAttribute`、`DynamicPlaceholderTextUtil_GetPlaceholderPtr`（FR `0x0813D458` / LG `0x0813D430`）、`_call_via_r6` |
| `RenderTextHandleBold` | `0x08005F90..0x0800611C` | 396 | 依赖 `CpuSet`（FR `0x081C7A88` / LG `0x081C7A64`） |
| `SpriteCB_TextCursor` | `0x0800611C..0x0800616C` | 80 | 文本光标精灵回调（依赖 `struct Sprite`） |
| `CreateTextCursorSprite` | `0x0800616C..0x08006204` | 152 | 依赖精灵系统（`LoadSpriteSheet`、`LoadSpritePalette`、`CreateSprite`、`gSprites`） |
| `DestroyTextCursorSprite` | `0x08006204..0x08006234` | 48 | 依赖精灵系统（`DestroySprite`、`FreeSpriteTilesByTag`、`FreeSpritePaletteByTag`） |

此外，`0x08003AF0..0x08005348` 为窗口系统模块（`window.c`，含 `CopyWindowToVram`、`BlitBitmapRectToWindow`、`FillWindowPixelRect`、`FillWindowPixelBuffer`、`ScrollWindow` 等），紧邻文本打印器，与文本引擎直接耦合。

## 3. 已验证的日版与美版差异

1. **`struct TextPrinter` 体积差异**：日版为 **32 字节（`0x20`）**，缺少美版末尾的 `minLetterSpacing` 与 `japanese` 两个字段（美版为 36 字节 `0x24`）。
2. **字形解压与宽度接口无 `isJapanese` 参数**：日版 `DecompressGlyph_*` 与 `GetGlyphWidth_*` 仅接收 `u16 glyphId`，直接读取日文字形与宽度表，无拉丁字形分支。
3. **`sGlyphWidthFuncs` 长度差异**：日版 `GetFontWidthFunc` 仅遍历 6 项（字体 `0..5`），不含美版的 Braille 表项。
4. **`RenderText` 扩展控制码精简**：日版 `0x11`（`CLEAR`）、`0x12`（`SKIP`）、`0x13`（`CLEAR_TO`）、`0x14`（`MIN_LETTER_SPACING`）仅跳过 1 字节参数并返回 `RENDER_REPEAT`；`0x15`（`JPN`）、`0x16`（`ENG`）直接返回 `RENDER_REPEAT`；绘制字形后统一按 `gGlyphInfo.width + letterSpacing` 推进横坐标。
5. **版本间 ROM 符号偏移**：日版叶绿相比火红在 `0x081CDFxx..0x081EFxxx` 文本只读数据表区及 `0x081C1xxx..0x081C7xxx`（`m4a` / `libgcc`）处整体偏移 `-0x24` 字节。

## 4. 双版本完整构建结果与 SHA-256

执行 `make firered && make leafgreen` 结果如下：

- **火红（`firered` / `BPRJ`）**
  - 文件大小：`16,777,216` 字节
  - SHA-256：`1e4af44b0c75cc8649bfb8649dc4ae5850bf5358bd6b9cd0bf779c99f9db1486`（**MATCH**）
  - C 语言编译段字节数：`7,728` 字节
- **叶绿（`leafgreen` / `BPGJ`）**
  - 文件大小：`16,777,216` 字节
  - SHA-256：`2957b392dc09fc8df45a660af5493368d7bd378d299862f4cc115998e9da0bf2`（**MATCH**）
  - C 语言编译段字节数：`7,728` 字节

## 5. 测试结果

执行 `make test`（`python3 -B -m unittest discover -s tests -v`）：**8/8 全部通过（0.663s）**。

- 保留原有 6 项测试：`test_regions`、`test_bad_regions`、`test_identity`、`test_wrong_code`、`test_no_fallback_bytes`、`test_strings`。
- 新增 2 项测试：
  - `test_target_imports_and_symbols`：验证 `TARGET_IMPORTS` 与 `TARGET_SYMBOLS` 的分版本注入以及重复偏移、与 C 段重叠、重复符号名、越界 ROM 地址等反例拦截。
  - `test_text`（`tests/text.c`）：在宿主 `cc -std=c99 -Wall -Werror` 下对 `DeactivateAllTextPrinters`、`IsTextPrinterActive`、`GenerateFontHalfRowLookupTable`、`SaveTextColors`、`RestoreTextColors`、`GetLastTextColor` 及空字体表下的 `AddTextPrinter` 进行合成数据行为校验。

## 6. 当前累计 C 语言还原进度

| 单元 | 地址区间 | 函数数 | 字节数 | 来源 |
| :--- | :--- | ---: | ---: | :--- |
| `arena_init` | `0x0800292C..0x0800295C` | 2 | 48 | 首版（Codex） |
| `heap` | `0x08002B80..0x08002C1C` | 6 | 156 | 首版（Codex） |
| `text_init` | `0x08002C1C..0x08002C28` | 1 | 12 | 首版（Codex） |
| `text_printer` | `0x08002C28..0x08003AF0` | 14 | 3,784 | 本轮（Gemini） |
| `text_fonts` | `0x08005348..0x08005C5C` | 14 | 2,324 | 本轮（Gemini） |
| `text_width` | `0x08005D90..0x08005DC0` | 1 | 48 | 本轮（Gemini） |
| `text_glyphs` | `0x08006234..0x0800668C` | 17 | 1,112 | 本轮（Gemini） |
| `string` | `0x08008900..0x080089F4` | 7 | 244 | 首版（Codex） |
| **合计** | — | **62** | **7,728** | — |

## 7. 遗留问题与下一轮建议

1. **补齐 `text.c` 剩余 6 个函数（1,448 B）**：优先匹配 `GetStringWidthFixedWidthFont`（`0x5C5C`）、`GetStringWidth`（`0x5DC0`）与 `RenderTextHandleBold`（`0x5F90`），再补入 `SpriteCB_TextCursor` / `CreateTextCursorSprite` / `DestroyTextCursorSprite`（`0x611C..0x6234`），完成后即可将 `text_fonts` + `text_width` + `text_glyphs` 合并为完整的连续 `text` 单元（`0x08005348..0x0800668C`，4,932 B）。
2. **推进窗口系统（`0x08003AF0..0x08005348`）**：紧接 `text_printer` 之后即为窗口管理核心（`CopyWindowToVram`、`BlitBitmapRectToWindow`、`FillWindowPixelRect`、`FillWindowPixelBuffer`、`ScrollWindow` 等），还原后可消除文本引擎对窗口模块的外部导入依赖，形成 `0x08002C1C..0x0800668C` 的大段连续 C 还原区间。
3. **只读数据表独立迁移**：本轮将 `sFontHalfRowOffsets`、`sKeypadIcons`、`sWindowVerticalScrollSpeeds` 等仍保留在原版 ROM 中以保持严格 `.unexpected == 0` 约束；后续待窗口与文本逻辑全部还原后，可再评估是否扩展 `.rodata` 段映射机制。
