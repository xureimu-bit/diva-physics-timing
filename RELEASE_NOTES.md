## 未发布

- `physics.ini` 新增两个独立的启动开关：`[Runtime] LogEnabled=0` 禁止写入日志并保留旧文件；`ConfigHotReloadEnabled=0` 停止每 500 ms 定时重读。默认保持原样，修改开关后需重启游戏。关闭定时重读不会影响启动读取或 ReShade 的「应用并保存」。

Diva Physics Timing 0.1.18（实验预发布）

独立调节头发和裙子/服装的 20–60 Hz 物理频率，带分组开关、显示插值与可选发束平滑。附 ReShade 中文面板，可运行中应用并保存。

将 ZIP 解压到游戏根目录，在 DMM 勾选 Diva Physics Timing。面板需要支持 addon 的 ReShade；未安装 ReShade 时也可编辑 physics.ini。首次安装默认关闭总修正；更新前备份原配置。

头发横向平移颤动仍有局限，可关闭头发修正、保留服装修正。物理频率升高可能减小摆动幅度。本模组不设置渲染 FPS。

14 项自动测试通过；安装包沿用已做游戏内验证的构建。详细安装、参数、构建与局限见仓库 README。项目自己的代码为 MIT，第三方许可证随包保留。
