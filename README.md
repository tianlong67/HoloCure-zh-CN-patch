# HoloCure 简体中文汉化补丁 v1.0.7

适用于 **HoloCure - Save the Fans! v0.7.1746645739**，基于
`Aurie v2.0.2`、`YYToolkit v5.0.0c`、`CallbackManagerMod v1.1.2` 与
`HoloCureLanguagePackMod v1.1.1`。

补丁不会修改原版 `data.win`，也不依赖替换 `HoloCure.exe.orig`。当前电脑上的游戏目录已经安装完成，可直接启动游戏。

## v1.0.7 修复

- **修正下注数字和最低／最高值高低不齐**：实测 v1.0.6 的 `obj_PlaceBet` 实例判断没有命中绘制回调的 `Self`，因此界面没有变化。现在不再依赖实例识别，改为直接检查绘制参数：纯十进制数字（如 `0`–`9`、`10`、`1000`）保持游戏原生基线。
- 含符号或格式的战斗 HUD 数值（如 `123 / 123`、`+60%`、`00:19`）仍会正常上移，继续避开横线。

## v1.0.6 修复

- 尝试按 `obj_PlaceBet` 实例识别下注面板，但绘制回调的 `Self` 未命中该实例，因此未产生效果，已由 v1.0.7 替代。

## v1.0.5 修复

- **修复赌场下注数值不显示**：真正的根因是 Mod 接管 `draw_text*` 后，`getTextSwapMapping()` 把非字符串参数直接替换成了空字符串。游戏把下注额、最低额、最高额作为数字传入，因此原先绘制的内容被清空了。
- 现在数字参数会按游戏原值转成文字，不再被丢弃。该修改覆盖全部 12 个 `draw_text*` 绘制钩子，同时保留文字翻译和动态片段替换。

## v1.0.4 追加

- 补齐英式 `colour` 拼写的绘制别名入口（此版本尚未定位数字参数被清空的根因，数值问题由 v1.0.5 修复）：
  - `draw_text_colour`
  - `draw_text_ext_colour`
  - `draw_text_transformed_colour`
  - `draw_text_ext_transformed_colour`
- 诊断日志已确认下注标签走 `draw_text_ext_color|0` 与 `scribble|0`。

## v1.0.3 修复

- **修正 Holo 小屋暂停菜单偏上**：“背包／建造模式／设置／返回标题”不再套用 4 像素基线上移，恢复控件原始垂直位置。
- **修正赌场下注面板**：“下注：／最低：／最高：／重置／确认下注”同样恢复原位；其中“最低下注／最高下注”精简为“最低／最高”，给数值留出空间并降低两行标题的拥挤感。
- **匹配逻辑修复**：绘制钩子收到的是已经翻译的中文，现已使用中文 UTF-8 标记做子串匹配，不再依赖英文原名或“整串完全相等”；即使文本两侧带空格或颜色标签也能命中。
- **补齐绘制入口**：增加 `draw_text_ext`、`draw_text_transformed`、`draw_text_ext_transformed`、`draw_text_transformed_color`、`draw_text_ext_transformed_color` 的兼容处理，避免字体与偏移只覆盖旧入口。
- 诊断日志确认：Holo 小屋暂停菜单与赌场下注相关文本实际应用的纵向偏移为 `0`，而“暴击”等下划线区域仍保留上移。

## v1.0.2 新增

- **抽卡庆祝界面中文化**：补齐 `obj_Shop_Draw_75` 中运行时绘制、此前未进入普通文本表的硬编码文案：
  - `CONGRATULATIONS!!!` → `恭喜！！！`
  - `NAME RANK UP!!!` → `NAME 升阶！！！`
  - `NAME UNLOCKED!!!` → `NAME 已解锁！！！`
  - `OUTFIT GET!!!` → `获得服装！！！`
- **商店界面硬编码标签中文化**：补齐 `SHOP`、`CHARACTERS`、`Weapons`、`Items`、`Collabs`、`S.Collabs`、`ALERT!`、`SOLD!`、`COST:`、`Found:`、`Redeem x`、`G. RANK:` 等可见标签。
- 实机重复抽取验证：庆祝界面显示“恭喜！！！”与“AMELIA WATSON 升阶！！！”；角色舞台名按约定保留原文。

## v1.0.1 修复

- **修复横线压住文字和数字**：Fusion Pixel 的字面比游戏原字体更高、基线更低，原标题下划线、属性横线和分隔线会切到汉字及百分数。自定义语言绘制现在整体上移 `4` 像素，实机确认“HP / ATK / SPD / 暴击 / G.RANK”等带横线的区域已留出间隙。
- **修复 Holo 小屋大量 `undefined`**：这是上游 Mod 对运行时动态文本的已知限制。语言包现在写入游戏原生 `eng` 槽位，静态文本仍全部覆盖为中文；运行时拼接的通知可以正常解析，不再变成 `undefined`。
- **动态通知中文化**：修复版 DLL 会处理 Holo 小屋的动态英文片段，例如：
  - `Player has arrived!` → `Player 来了！`
  - `Player has left.` → `Player 离开了。`
  - `Player watered some crops.` → `Player 给农作物浇水了。`
  - `Player fished up [fish]` → `Player 钓到了[fish]`
  - `Player lost all their UsaChips and ran home crying.` → `Player 输光了所有兔田筹码，哭着跑回家了。`
- 升级安装时会自动移除 v1.0.0 的旧 `SimplifiedChinese.lang`，避免留下重复语言包。

## 基础汉化内容

- 全量简体中文语言包：**1,725 个条目**全部覆盖，包含菜单、角色、武器、道具、技能、成就、对话、Holo 小屋、赌场等文本。
- 术语与成员名统一；数值和机制以英文原版为准，同时参考日文语气与梗。
- 使用开源像素字体 `Fusion Pixel 12px Proportional zh_hans`，按实际用字子集化：`1,781` 字形、约 `315 KB`。
- 补充翻译游戏内硬编码的静态 UI 标签，例如“选择你的偶像”“选择模式”“选择关卡”“准备阶段”“升级！”“拾取范围”“急速”“>> 武器”“>> 技能”等。
- 修复原 Mod 按 UTF-8 字节切字导致的乱码与叠字，并将自定义字体行距从 `10` 调整为 `14`。
- 兼容原 Mod 对二维数组末尾空字符串的截断行为：`woodAxes` 与 `mineralPicks` 的空说明槽位在语言文件中编码为不可见空格，避免角色选择时触发 `InitMaterials` 崩溃。

## 包内文件

| 路径 | 说明 |
| --- | --- |
| `LanguagePacks/eng.lang` | 最终简体中文语言包；占用 `eng` 槽位以兼容动态文本 |
| `LanguagePacks/fusion-pixel-12px-zh-cn-sub.ttf` | 子集化中文像素字体 |
| `LanguagePacks/SavedLanguage` | 内容为 `eng`，启动时自动启用该语言包 |
| `mods/aurie/HoloCureLanguagePackMod.dll` | 修复 UTF-8 换行、中文行距、基线和动态通知的编译版 Mod |
| `install.ps1` / `uninstall.ps1` | 安装与还原脚本 |
| `restore-stock/` | 原版 `HoloCureLanguagePackMod v1.1.1` DLL，用于还原 |
| `licenses/`、`source/` | 字体与 Mod 许可证、修改后的完整源码文件及上游源码包 |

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

也可以手动把 `LanguagePacks` 内的三个文件复制到游戏的 `LanguagePacks` 目录，并把 `mods\aurie\HoloCureLanguagePackMod.dll` 覆盖到游戏的 `mods\aurie` 目录。**必须使用包内修复版 DLL**。

## 语言槽位说明

游戏原始语言内部标识为 `eng`、`jp`、`Id`。本补丁把语言包命名为 `eng.lang`，在启动时覆盖 `eng` 槽位中的静态文本，并让 `SavedLanguage` 保存为 `eng`。因此：

- 游戏界面与文本表显示中文；
- Holo 小屋等运行时动态生成的文本会落到已定义的英文模板，再经修复 DLL 转换已知中文片段，不会再查到 `undefined`；
- 若想恢复游戏原生英文，请直接运行 `uninstall.ps1`，不要只在设置菜单里切换语言。

## 还原

关闭游戏后，在管理员 PowerShell 中执行：

```powershell
.\uninstall.ps1
```

脚本只删除本补丁的 `eng.lang`、字体、`SavedLanguage`（以及旧版 `SimplifiedChinese.lang` 如果存在），并把 `restore-stock` 中的原版 Mod DLL 恢复回去；不会触碰存档、原版游戏数据或 Aurie 框架。

## 验证记录

- 语言包构建：`1,725` 个键、`3,605` 个字符串叶节点（含空字符串结构槽位）；类型、嵌套维度、颜色标签顺序、换行数量、非法字符检查全部通过。
- 逐行模拟 Mod 的 C++ 解析器：最终 `1,781` 行映射/直换全部往返一致，`0` 错误。
- 字体子集：实际显示所需 `1,757` 个码点全部覆盖，无缺字。
- 实机验证：标题、开场、角色与服装选择、模式/关卡选择、准备画面、战斗 HUD、升级三选一均正常；带横线属性栏的汉字和数字已离线上移。
- Holo 小屋实机验证：进入后动态通知显示为“Tsukumo Sana来了！”“凑阿库娅 来了！”，不再出现 `undefined`。
- 商店抽卡实机验证：商店分类显示中文，重复抽取后的庆祝层显示“恭喜！！！”“AMELIA WATSON 升阶！！！”。
- 最终构建 SHA-256：
  - `eng.lang`：`54EE2392FA8BFE07861C08E430D23167FFD06B62E6127C5BECD0DDE8B128F84B`
  - `fusion-pixel-12px-zh-cn-sub.ttf`：`F688E2057F39019F53D8D668987019DEBCC3F54CCC2AF326166CA636005368D4`
  - `HoloCureLanguagePackMod.dll`：`780B0F28F2921F0DB0CD93AA8CF15537D3E88FF73A1E1F6FD7B53F8E48EDB84D`

## 已知边界

- 未收录的运行时动态英文片段会显示英文而不是 `undefined`；常规缩写 `HP`、`ATK`、`SPD`、`LV`、`Boss` 按玩家习惯保留。
- 右上角 `LV: 1`、关卡标题 `STAGE 1 - 大草原`、大型 `GO!!` 图像等运行时拼接或图形化内容仍保留英文。
- 英文/印尼成员名、歌曲名、制作人员名单及无统一中文译名的粉丝群体专名按惯例保留原文；日文成员名使用社区常见简体中文译名。
- 本补丁是非官方同人汉化，不包含游戏本体素材，也不代表 HoloCure、Cover 或 Mod 原作者官方立场。

## 许可证与致谢

- `HoloCureLanguagePackMod`：PippleCultist 及贡献者，GNU AGPL v3；修改后的 `BuiltInFunctions.cpp`、`ModuleMain.cpp/.h`、`ScriptFunctions.cpp` 收录于 `source/`，原上游源码包亦一并提供。
- `Fusion Pixel Font`：TakWolf 及上游字体贡献者，SIL Open Font License 1.1；相关许可证均收录于 `licenses/`。
- 感谢原 Mod 作者、字体作者，以及此前 Antigravity 阶段完成的文本提取、初译和术语表工作。
