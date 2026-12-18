# GEMINI_HANDOFF_TEXT_02 — 日版火红／叶绿文本、窗口与位图模块第二轮交接

- **开发分支**：`gemini/text-engine`（未触碰 `main`，未推送 GitHub）
- **代码提交 SHA**：`31526870ae2ced8f4500d82def8288d36c7dd0b2`
- **接续基线**：第一轮提交 `08f3522418885fb577e765f90e914e827d09a516`（累计 62 个函数 / 7,728 字节）
- **本轮新增成果**：净新增 **38 个匹配 C 函数**（**+7,680 字节**），并彻底打通 `0x08002C1C..0x0800668C` 共 **14,960 字节** 的连续 C 源码匹配区段（涵盖 `text_init`、`text_printer`、`window`、`blit`、`window_8bpp`、`text`）。
- **当前累计进度**：**100 个匹配 C 函数 / 15,408 字节**（火红、叶绿共用源码，双版本 16,777,216 字节逐字节一致）。

---

## 1. 本轮新增匹配函数清单（按编译单元与地址排序）

以下全部函数在日版火红（`BPRJ`）与日版叶绿（`BPGJ`）中的 ROM 偏移完全一致，且均由同一份 C 源码经原版 `agbcc` 编译并逐字节匹配。`span` 为包含尾部对齐填充的段内跨度，`sym` 为 ELF 符号净字节数。

### 1.1 `src/text.c` 补齐剩余 6 函数（原 `text_fonts`/`text_width`/`text_glyphs` 已合并为完整 `src/text.c`，`0x08005348..0x0800668C`，38 函数 / 4,932 B）

| 函数名 | 火红地址 | 叶绿地址 | 字节数（span / sym） | 说明 |
| --- | --- | --- | ---: | --- |
| `GetStringWidthFixedWidthFont` | `0x08005C5C` | `0x08005C5C` | 308 B (306 B) | 等宽字体字符串宽度计算 |
| `GetStringWidth` | `0x08005DC0` | `0x08005DC0` | 464 B (462 B) | 含日版特有换行清零逻辑与 `EXT_CTRL_CODE_FONT` 分支布局 |
| `RenderTextHandleBold` | `0x08005F90` | `0x08005F90` | 396 B (396 B) | 粗体文本直接解压至像素缓冲 |
| `SpriteCB_TextCursor` | `0x0800611C` | `0x0800611C` | 80 B (78 B) | 文本光标精灵动画回调 |
| `CreateTextCursorSprite` | `0x0800616C` | `0x0800616C` | 152 B (152 B) | 创建文本光标精灵 |
| `DestroyTextCursorSprite` | `0x08006204` | `0x08006204` | 48 B (48 B) | 销毁文本光标精灵并释放图块与调色板 |

小计：**6 个新增函数 / +1,448 字节**。

### 1.2 `src/window.c`（`0x08003AEC..0x08004A2C`，21 函数 / 3,904 B）

> 注：第一轮归入 `text_printer.c` 末尾的 `0x08003AEC`（4 B，`bx lr`）经核对实为 `window.c` 开头且被 `InitWindows`/`AddWindow`/`RemoveWindow`/`FreeAllWindowBuffers` 用作哨兵指针的 `nullsub_8`。本轮已将其归位至 `src/window.c`，`src/text_printer.c` 收敛为 `0x08002C28..0x08003AEC`（13 函数 / 3,780 B），并从 `tools/layout.py` 的 `IMPORTS` 中移除了 5 个原窗口导入符号（`CopyWindowToVram`、`BlitBitmapRectToWindow`、`FillWindowPixelRect`、`FillWindowPixelBuffer`、`ScrollWindow`）。

| 函数名 | 火红地址 | 叶绿地址 | 字节数（span / sym） |
| --- | --- | --- | ---: |
| `nullsub_8`（归位，原 `ClearTextSpan`） | `0x08003AEC` | `0x08003AEC` | 4 B (2 B) |
| `InitWindows` | `0x08003AF0` | `0x08003AF0` | 448 B (448 B) |
| `AddWindow` | `0x08003CB0` | `0x08003CB0` | 344 B (344 B) |
| `RemoveWindow` | `0x08003E08` | `0x08003E08` | 144 B (144 B) |
| `FreeAllWindowBuffers` | `0x08003E98` | `0x08003E98` | 84 B (84 B) |
| `CopyWindowToVram` | `0x08003EEC` | `0x08003EEC` | 128 B (126 B) |
| `PutWindowTilemap` | `0x08003F6C` | `0x08003F6C` | 96 B (96 B) |
| `PutWindowRectTilemapOverridePalette` | `0x08003FCC` | `0x08003FCC` | 184 B (184 B) |
| `ClearWindowTilemap` | `0x08004084` | `0x08004084` | 80 B (80 B) |
| `PutWindowRectTilemap` | `0x080040D4` | `0x080040D4` | 176 B (176 B) |
| `BlitBitmapToWindow` | `0x08004184` | `0x08004184` | 56 B (56 B) |
| `BlitBitmapRectToWindow` | `0x080041BC` | `0x080041BC` | 192 B (192 B) |
| `BlitBitmapRectToWindowWithColorKey` | `0x0800427C` | `0x0800427C` | 200 B (200 B) |
| `FillWindowPixelRect` | `0x08004344` | `0x08004344` | 140 B (140 B) |
| `CopyToWindowPixelBuffer` | `0x080043D0` | `0x080043D0` | 88 B (88 B) |
| `FillWindowPixelBuffer` | `0x08004428` | `0x08004428` | 76 B (76 B) |
| `ScrollWindow` | `0x08004474` | `0x08004474` | 964 B (962 B) |
| `CallWindowFunction` | `0x08004838` | `0x08004838` | 80 B (80 B) |
| `SetWindowAttribute` | `0x08004888` | `0x08004888` | 148 B (146 B) |
| `GetWindowAttribute` | `0x0800491C` | `0x0800491C` | 228 B (226 B) |
| `GetNumActiveWindowsOnBg` | `0x08004A00` | `0x08004A00` | 44 B (44 B) |

小计：**20 个净新增函数 / +3,900 字节**（含归位的 `nullsub_8` 共 21 函数 / 3,904 B）。

### 1.3 `src/blit.c`（`0x08004A2C..0x08005000`，5 函数 / 1,492 B）

| 函数名 | 火红地址 | 叶绿地址 | 字节数（span / sym） |
| --- | --- | --- | ---: |
| `BlitBitmapRect4BitWithoutColorKey` | `0x08004A2C` | `0x08004A2C` | 68 B (68 B) |
| `BlitBitmapRect4Bit` | `0x08004A70` | `0x08004A70` | 480 B (478 B) |
| `FillBitmapRect4Bit` | `0x08004C50` | `0x08004C50` | 188 B (188 B) |
| `BlitBitmapRect4BitTo8Bit` | `0x08004D0C` | `0x08004D0C` | 592 B (590 B) |
| `FillBitmapRect8Bit` | `0x08004F5C` | `0x08004F5C` | 164 B (164 B) |

小计：**5 个新增函数 / +1,492 字节**。

### 1.4 `src/window_8bpp.c`（`0x08005000..0x08005348`，7 函数 / 840 B）

| 函数名 | 火红地址 | 叶绿地址 | 字节数（span / sym） |
| --- | --- | --- | ---: |
| `nullsub_9` | `0x08005000` | `0x08005000` | 4 B (2 B) |
| `AddWindow8Bit` | `0x08005004` | `0x08005004` | 264 B (264 B) |
| `FillWindowPixelBuffer8Bit` | `0x0800510C` | `0x0800510C` | 64 B (64 B) |
| `FillWindowPixelRect8Bit` | `0x0800514C` | `0x0800514C` | 140 B (140 B) |
| `BlitBitmapRectToWindow4BitTo8Bit` | `0x080051D8` | `0x080051D8` | 204 B (204 B) |
| `CopyWindowToVram8Bit` | `0x080052A4` | `0x080052A4` | 120 B (118 B) |
| `GetNumActiveWindowsOnBg8Bit` | `0x0800531C` | `0x0800531C` | 44 B (44 B) |

小计：**7 个新增函数 / +840 字节**。

---

## 2. 本轮计划范围内已匹配与未匹配清单

- **已匹配**：`text.c` 全部 38 函数、`window.c` 全部 21 函数、`blit.c` 全部 5 函数、`window_8bpp.c` 全部 7 函数，全部 100% 匹配。
- **未匹配**：**0 个**（本轮目标区段 `0x08002C1C..0x0800668C` 内无任何空洞或跳过函数）。

---

## 3. 双版本完整构建结果与 SHA-256 验证

执行 `make firered && make leafgreen` 实际输出：

- **火红（`BPRJ`）**
  - 文件大小：`16,777,216` 字节
  - SHA-256：`1e4af44b0c75cc8649bfb8649dc4ae5850bf5358bd6b9cd0bf779c99f9db1486` — **MATCH**
  - C 编译段合计：`15,408` 字节
- **叶绿（`BPGJ`）**
  - 文件大小：`16,777,216` 字节
  - SHA-256：`2957b392dc09fc8df45a660af5493368d7bd378d299862f4cc115998e9da0bf2` — **MATCH**
  - C 编译段合计：`15,408` 字节

---

## 4. 测试结果

新增 `tests/window_blit.c`（覆盖 4bpp/8bpp 位图填充与透明色键拷贝、窗口属性读写与只读属性反例拦截、`CallWindowFunction` 回调、窗口像素滚动），并在 `tests/test_build.py` 中注册 `test_window_blit`。

执行 `make test` 结果：**9 / 9 全部通过（OK）**
- `test_bad_regions` ... ok
- `test_identity` ... ok
- `test_no_fallback_bytes` ... ok
- `test_regions` ... ok
- `test_strings` ... ok
- `test_target_imports_and_symbols` ... ok
- `test_text` ... ok
- `test_window_blit` ... ok
- `test_wrong_code` ... ok

---

## 5. 当前累计 C 语言还原进度

| 编译单元 | ROM 偏移（双版本一致） | 函数数 | 字节数 |
| --- | --- | ---: | ---: |
| `src/arena_init.c` | `0x0800292C..0x0800295C` | 2 | 48 B |
| `src/heap.c` | `0x08002B80..0x08002C1C` | 6 | 156 B |
| `src/text_init.c` | `0x08002C1C..0x08002C28` | 1 | 12 B |
| `src/text_printer.c` | `0x08002C28..0x08003AEC` | 13 | 3,780 B |
| `src/window.c` | `0x08003AEC..0x08004A2C` | 21 | 3,904 B |
| `src/blit.c` | `0x08004A2C..0x08005000` | 5 | 1,492 B |
| `src/window_8bpp.c` | `0x08005000..0x08005348` | 7 | 840 B |
| `src/text.c` | `0x08005348..0x0800668C` | 38 | 4,932 B |
| `src/string.c` | `0x08008900..0x080089F4` | 7 | 244 B |
| **累计合计** | — | **100** | **15,408 B** |

> 其中 `0x08002C1C..0x0800668C` 已形成连续无间隙的 **14,960 字节** 纯 C 匹配区段。

---

## 6. 遗留问题与下一轮建议

1. **向前衔接背景引擎 `bg.c`（`0x08000F50..0x0800292C`）与堆核心 `alloc.c`（`0x0800295C..0x08002B80`）**：
   - 本轮 `window.c` 与 `window_8bpp.c` 直接依赖的 8 个背景接口（`BgTileAllocOp`、`LoadBgTiles`、`GetBgAttribute`、`SetBgTilemapBuffer`、`GetBgTilemapBuffer`、`CopyBgTilemapBufferToVram`、`FillBgTilemapBufferRect`、`WriteSequenceToBgTilemapBuffer`）均位于 `bg.c`；
   - `alloc.c` 仅剩 4 个函数（`ArenaAlloc`、`ArenaFree`、`ArenaAllocZeroed`、`ArenaCheck`，共 548 B），完成后可把 `0x0800292C..0x0800668C` 连成一整块（15,712 B）。
2. **向后推进 `string_util.c`（`0x080089F4` 之后）或 `sprite.c`（`0x0800668C` 之后）**：
   - `text.c` 依赖的 6 个精灵接口（`CreateSprite`、`DestroySprite`、`LoadSpriteSheet`、`FreeSpriteTilesByTag`、`LoadSpritePalette`、`FreeSpritePaletteByTag`）都在 `0x0800668C..0x08008900` 区间内；
   - 推进 `sprite.c` 可直接与 `0x08008900` 的 `string.c` 接壤。
3. **只读数据表暂保留在 `TARGET_SYMBOLS`**：`sDummyWindowTemplate`、`sFontHalfRowOffsets`、字体字模与宽度表等继续由 `TARGET_SYMBOLS` 提供，待代码段覆盖更完整后再统一规划 `.rodata` 迁移。
