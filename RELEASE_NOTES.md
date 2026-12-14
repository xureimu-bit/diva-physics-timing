## Diva Physics Timing 0.1.18.1

修复了 ReShade 面板保存时可能覆盖其他设置的问题。现在可以保持面板打开，编辑 `physics.ini`，等游戏重新读取后再用面板调整其他选项。点「应用并保存」只会写入面板里改过的项目。

- 改善旧配置的服装插值显示，保留布料与骨骼裙子的不同设置。
- 修正深层物理链的更新频率，使子节点跟随最上层物理父节点。诊断采样也不再要求先开启根节点捕获。

### 安装和更新

双模组用户可直接使用[简中整合包](https://github.com/xureimu-bit/diva-native-dlss/releases/tag/easy-setup-v1.4.0-rc.5.1)。手动安装请下载 **DivaPhysicsTiming-0.1.18.1.zip**，退出游戏后操作。

- 首次安装请将 `mods` 文件夹放进游戏根目录，在 DMM 启用 Diva Physics Timing。独立包默认关闭总修正。
- 更新时请备份并保留现有的 `physics.ini` 和 `config.toml`，替换 `mods/Diva Physics Timing/DivaPhysicsTiming.dll`。
- 使用 ReShade 时请**同时替换** `DivaPhysicsControls.addon64`。默认位置是游戏根目录，设置了自定义插件目录的玩家请放到对应位置。打开 ReShade 的「插件」页，展开 Diva Physics Controls。
- 这次是 0.1.18 的修订包。模组内部仍显示 0.1.18，请按压缩包名或校验值区分版本。

### 验证与限制

Windows x64 原生测试 14 项通过。在 ReShade 6.8.0 实测，外部修改头发频率后再用面板开启额外平滑，两项均保留。快速横移时部分发型仍可能颤动，可以关闭头发修正并保留服装修正。

[PR #3](https://github.com/xureimu-bit/diva-physics-timing/pull/3) · [使用说明](https://github.com/xureimu-bit/diva-physics-timing/blob/v0.1.18.1/README.md) · 项目代码采用 MIT，第三方许可随包提供。Codex 参与了开发和验证。
