# HoloCure 简体中文汉化补丁

适用于 **HoloCure - Save the Fans! v0.7.1746645739**，基于
`Aurie v2.0.2`、`YYToolkit v5.0.0c`、`CallbackManagerMod v1.1.2` 与
`HoloCureLanguagePackMod v1.1.1`。

补丁不会修改原版 `data.win`，也不依赖替换 `HoloCure.exe.orig`。当前电脑上的游戏目录已经安装完成，可直接启动游戏。

## 已实现内容

- 全量简体中文语言包：**1,725 个条目**全部覆盖，包含菜单、角色、武器、道具、技能、成就、对话、Holo 小屋、赌场等文本。
- 术语与成员名统一；数值和机制以英文原版为准，同时参考日文语气与梗。
- 使用开源像素字体 `Fusion Pixel 12px Proportional zh_hans`，按实际用字子集化：`1,779` 字形、约 `315 KB`，启动无需加载完整 `7.3 MB` 字体。
- 补充翻译游戏内硬编码的静态 UI 标签，例如“选择你的偶像”“选择模式”“选择关卡”“准备阶段”“升级！”“拾取范围”“急速”“>> 武器”“>> 技能”等。
- 修复原 Mod 的中文排版问题：
  - 原 `drawWrappingText` 按字节二分截取，会切断 UTF-8 汉字，造成乱码和叠字；补丁改为按完整 UTF-8 字符边界换行。
  - 将自定义字体的行距从 `10` 调整为 `14`，消除多行中文上下重叠。
- 兼容原 Mod 对“二维数组末尾空字符串”的截断行为：`woodAxes` 与 `mineralPicks` 的空说明槽位在语言文件中编码为不可见空格，避免进入角色选择时触发 `InitMaterials` 崩溃。

## 包内文件

| 路径 | 说明 |
| --- | --- |
| `LanguagePacks/SimplifiedChinese.lang` | 最终简体中文语言包（UTF-8 无 BOM、LF 换行） |
| `LanguagePacks/fusion-pixel-12px-zh-cn-sub.ttf` | 子集化中文像素字体 |
| `LanguagePacks/SavedLanguage` | 让游戏启动时自动选择 `SimplifiedChinese` |
| `mods/aurie/HoloCureLanguagePackMod.dll` | 修正 UTF-8 换行与中文行距的自编译 Mod |
| `install.ps1` / `uninstall.ps1` | 安装与还原脚本 |
| `restore-stock/` | 原版 `HoloCureLanguagePackMod v1.1.1` DLL，用于还原 |
| `licenses/`、`source/` | 字体与 Mod 许可证、修改后的源码及上游源码包 |

## 新电脑安装

前提：目标游戏已经按原项目说明安装好 Aurie、YYToolkit 和 CallbackManagerMod，并且 `mods\aurie` 目录存在。

在管理员 PowerShell 中进入本目录后执行：

```powershell
powershell -ExecutionPolicy Bypass -File .\install.ps1
```

默认游戏目录是：

```text
C:\Program Files (x86)\Steam\steamapps\common\HoloCure
```

如果游戏在其它位置：

```powershell
.\install.ps1 -GameDir "D:\SteamLibrary\steamapps\common\HoloCure"
```

也可以手动把 `LanguagePacks` 内的三个文件复制到游戏的 `LanguagePacks` 目录，并把 `mods\aurie\HoloCureLanguagePackMod.dll` 覆盖到游戏的 `mods\aurie` 目录。**必须使用包内修复版 DLL**，原版 Mod 会出现中文自动换行乱码。

## 使用与切换语言

启动游戏即可自动载入简体中文。若之后在游戏设置中切换了语言，语言列表中新增的自定义语言项名称为 `SimplifiedChinese`；选中并确认后，程序会在 `LanguagePacks\SavedLanguage` 写入该名称。

## 还原

关闭游戏后，在管理员 PowerShell 中执行：

```powershell
.\uninstall.ps1
```

脚本只删除本补丁的三个语言包文件，并把 `restore-stock` 中的原版 Mod DLL 恢复回去；不会触碰存档、原版游戏数据或 Aurie 框架。

## 验证记录

- 语言包构建：`1,725` 个键、`3,605` 个字符串叶节点（含空字符串结构槽位）；类型、嵌套维度、颜色标签顺序、换行数量、非法字符检查全部通过。
- 逐行模拟 Mod 的 C++ 解析器：最终 `1,765` 行映射/直换全部往返一致，`0` 错误。
- 字体子集：实际显示所需 `1,755` 个码点全部覆盖，无缺字。
- 实机验证：标题画面、开场字幕、角色选择、模式选择、关卡选择、准备画面、战斗 HUD、升级三选一均正常显示中文；角色选择与材料初始化不再崩溃，日志无 GameMaker 错误。
- 最终构建 SHA-256：
  - `SimplifiedChinese.lang`：`26594F7AEA68A97D01E51546F2BC051E5A92E240C5C94894501D9A087714EDFF`
  - `fusion-pixel-12px-zh-cn-sub.ttf`：`16E293EBAFFC6D93C7402ED941D002478187A2B4F606225B1D2B040C785ACE8A`
  - `HoloCureLanguagePackMod.dll`：`C7A365B03C1D56B55151927CB465D103CB7BA151111D9567FA09222BCF29988F`

## 已知边界

- 游戏运行时拼接或作为图像绘制的少数硬编码内容仍保留英文/缩写，例如右上角 `LV: 1`、关卡标题 `STAGE 1 - 大草原`、大型 `GO!!` 图形；常规缩写 `HP`、`ATK`、`SPD`、`LV`、`Boss` 按玩家习惯保留。
- 英文/印尼成员名、歌曲名、制作人员名单及无统一中文译名的粉丝群体专名按惯例保留原文；日文成员名使用社区常见简体中文译名。
- 本补丁是非官方同人汉化，不包含游戏本体素材，也不代表 HoloCure、Cover 或 Mod 原作者官方立场。

## 许可证与致谢

- `HoloCureLanguagePackMod`：PippleCultist 及贡献者，GNU AGPL v3；修改内容见 `source/ScriptFunctions.cpp` 与 `source/utf8-wrap-and-line-height.patch`。
- `Fusion Pixel Font`：TakWolf 及上游字体贡献者，SIL Open Font License 1.1；相关许可证均收录于 `licenses/`。
- 感谢原 Mod 作者、字体作者，以及此前 Antigravity 阶段完成的文本提取、初译和术语表工作。
