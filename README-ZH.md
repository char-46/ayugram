# AyuGram

![AyuGram Logo](.github/AyuGram.png)

[English](README.md) | [Русский](README-RU.md) | [中文]

AyuGram 是 Telegram Desktop 的一个分支。本仓库基于
[Bush2021/ayugram](https://github.com/Bush2021/ayugram)，后者基于
[AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop) 与
[Telegram Desktop](https://github.com/telegramdesktop/tdesktop)。本仓库在该代码基础上
增加了多后端凭据层。

上游变更会合并进本分支，并通过 GitHub Actions 构建。开发版本发布于
[Nightly](https://github.com/char-46/ayugram/releases/tag/nightly) 预发布页，
版本构建跟随上游发布。

## 多账户后端

本分支增加按账户区分的 MTProto 凭据。每个账户保存自己的 `apiId`、`apiHash` 和 DC
配置，所有账户同时保持连接。认证请求从当前账户的连接读取凭据，而不是从编译期常量读取。

- `Backend::Info` 保存 `apiId`、`apiHash` 和 DC 端点，支持 JSON 导入导出。官方后端
  回退到 `config.h` 中的值。
- `MTP::Instance::Fields` 携带 `apiId` 与 `apiHash`，每个账户拥有一个
  `MTP::Instance`。
- `auth.sendCode`、`auth.exportLoginToken`、`auth.initPasskeyLogin` 以及
  `initConnection` 使用当前实例的凭据。
- `Main::Account` 将后端凭据保存在本地偏好设置中。官方账户不保存覆盖值，使用内置凭据。

在“设置 > AyuGram > Backends”页面可以管理已保存的后端：粘贴 JSON 或导入 `.json`
文件添加后端，也可在同一页面删除。选定一个默认后端后，之后添加的账户使用它的凭据，
其 `dcOptions` 列表会替换这些账户的数据中心地址。该页面的界面文字目前只有英文。

尚未实现：二维码导入、账户列表按后端分组。详见 [MULTIBACKEND.md](MULTIBACKEND.md)。

## 本分支的功能

### 个人资料音乐封面

个人资料中，音乐与余额条目下方显示专辑封面卡片。缺失的封面可以获取，卡片可以使用
封面中的颜色。

### Windows 上的 Qt 6 调整

Windows 构建使用 Qt 6。本分支调整了中日韩字体回退和 Qt 6 弹出菜单行为。翻译语言
偏好按语言名称保存，因此从 Qt 5 构建迁移到 Qt 6 构建后仍然有效。

### Windows 上的罕见文字

界面字体缺少的字符会使用 Windows 的回退字体，例如 Sans Serif Collection 和
Segoe UI Historic。Linear A、Tai Tham、Yi、Bamum 等文字无需额外字体即可显示。
Windows 10 没有 Sans Serif Collection，其中部分文字仍会显示为方框。

### OpenAI 翻译

消息翻译可以使用 OpenAI 或兼容服务。模型、API 端点、API 密钥、系统提示和翻译提示
均可配置，同时支持 Responses 与 Chat Completions 端点。API 密钥保存在加密的本地
设置中。选择外部服务时会显示发送的数据及目标。

### 中日韩文字间距

在中日韩文字与拉丁字母或数字之间加入空格，规则参照 pangu.js。在消息、说明文字、
链接预览、会话列表预览和通知中，该改动只影响显示；引用、复制出的文本和保存的消息
保持原文。另有选项可为发出或编辑的消息加入空格。代码、链接、提及、话题标签和自定义
表情不受影响。

### 转发消息的原始日期

"转发自"一行显示消息最初发送的时间，例如"转发自 Durov • 3月12日 14:30"。气泡角落的
时间仍表示消息到达会话的时间。开启"显示消息秒数"后，原始时间包含秒数，该选项位于
AyuGram 的"会话"设置中"消息"分类下。

### 设置备份

"其他"页面中的导出设置与导入设置会保存和恢复一个 JSON 文件。它包含 Telegram Desktop
设置、实验性设置、键盘快捷键、每个已登录账户的本地设置、AyuGram 设置和消息过滤器。
窗口位置、设备、下载目录和界面缩放保留在本机。API 密钥和代理仅在选中时以明文写入。
导入时先将当前设置保存到 `tdata/ayu_backups`，然后重启应用。隐私、文件夹及其他云端
设置由 Telegram 保存，不在该文件内。

### 选择连续多条消息

当已选消息之间存在未选消息时，选择栏会显示"选择之间"。它选中第一条与最后一条已选
消息之间的所有消息。区间内缺失的消息会自动加载，包括话题和评论线程。最多可选择
100 条消息；超出时选择保持不变并出现提示。

### 共同群组中的消息

当与某用户共享群组时，其个人资料会显示"共同群组中的消息"。它列出该用户在每个共同
群组中最近的 20 条消息，按时间倒序排列。点击某条消息会跳转到对应会话。不搜索频道。

### 按 ID 提及

在输入框中输入 @ 和用户 ID（例如 @123456789）会提示该用户。在开启"隐藏成员"的群组中，
非管理员原本在提及列表中只能看到管理员，通过 ID 可以提及没有用户名的成员。提示只
包含已知用户，例如联系人或已打开过资料的用户。选择后插入其姓名，若存在用户名则插入
@用户名。

### 更新

AyuGram 在后台下载更新并在重启时安装，包括同一版本的重新构建，例如 `v7.5.2-r1`。
"更新通道"设置选择更新来源：

| 通道 | 安装内容 |
| --- | --- |
| Stable | 正式版本 |
| Beta | 正式版本与跟随 Telegram Desktop 测试版的预发布版本 |
| Nightly | 以上全部及每个开发分支构建 |

AyuGram 不会自动降级。切换通道或关闭"自动更新"会丢弃已下载的更新。本地编译的构建
不会自动更新，使用 MTProto 代理时也不检查更新。

### 隐私与外部请求

本分支移除了 AyuGram 的远程配置服务和崩溃报告上传路径。更新检查只从本仓库在 GitHub
上的 [Update files](https://github.com/char-46/ayugram/releases/tag/updates) 预发布页
下载文件，间隔为 8 至 16 小时。可在设置中关闭"自动更新"。

- 外部翻译和 GIF 搜索在发送数据前显示提示。
- 用户注册日期由用户 ID 在本地估算。向机器人查询更精确的日期是可选操作，并会先显示
  将要发送的内容。
- 从 iTunes Search 服务获取缺失的音乐封面默认关闭。相关设置会说明开启后发送的曲目
  信息。
- 语言包会被缓存，网络刷新限制为每天一次。
- "发送使用统计"控制频道帖子观看时长、打开的链接与媒体、音乐收听时长的上报。幽灵模式
  的"不读消息"也会停止这些上报，并跳过将精选贴纸包和表情包标记为已读。
- Telegram 的 AI 改写不适用于秘密聊天。其他聊天中的自动改写需要 Telegram Premium。
- "不登录 Telegram 网站"会在打开 Telegram 自有网站时移除 Telegram 添加的登录令牌。
- "禁用全局搜索"会阻止会话列表向 Telegram 请求与输入内容匹配的公开群组和频道。
- 链接打开规则会从打开的链接中移除指定参数，例如 `utm_source` 或 YouTube 的 `si`，
  也可以重定向域名，例如将 reddit.com 指向 old.reddit.com。默认没有规则。消息中的
  原始链接保持不变。

### 其他改动

- 广告有三种模式：显示广告、伪装和严格屏蔽。伪装模式请求广告但将其隐藏；严格屏蔽
  跳过广告请求。
- "改进链接预览"使用的域名可按规则编辑，每行一条，例如 `x.com fixupx.com`。`*.`
  前缀覆盖子域名并可以保留它们。
- 会话详情显示 API ID、平台、创建日期、会话是否接受秘密聊天和通话、服务器区域。
- 兼容性调整在上游界面代码变化时保留 AyuGram 设置，包括礼物按钮开关和过滤未添加的
  贴纸包。
- 标准转发可以使用"回复转发"。秘密聊天以及本分支通过复制或重新上传转发的消息不显示
  该选项。
- 构建提示包含源提交哈希。

### 秘密聊天（开发版本）

秘密聊天在 v7.2.9 之后加入，仅在开发版本中提供。它包含文本和媒体消息、加密密钥比对、
自毁计时器和加密本地存储。v7.2.9 正式版本不包含该功能。

## 下载与更新

### 开发版本

[Nightly](https://github.com/char-46/ayugram/releases/tag/nightly) 预发布页包含最新的
开发分支构建，可能含有正式版本之后新增的功能。

| 系统 | 下载 |
| --- | --- |
| Windows x64 | `AyuGram_nightly_windows_x64.zip` |
| macOS，Apple 芯片 | `AyuGram_nightly_macOS_arm64.zip` |

请解压完整压缩包。Windows 构建包含 `modules` 目录，必须与可执行文件保持同级。选择
Nightly 更新通道可持续接收这些构建。

### 正式版本

带版本号的安装包列在 [Releases](https://github.com/char-46/ayugram/releases) 中。
Windows 包名包含 `_windows_x64`，macOS 包名包含 `_macOS_arm64`。macOS 包适用于
Apple 芯片、macOS 12 或更高版本。较早的版本还包含 `_Qt6_win10+` Windows 包；这些
版本中的 `_windows_x64` 包使用 Qt 5。

### 从源码构建

参见 [Windows](docs/building-win.md)、[macOS](docs/building-mac.md) 和
[Linux](docs/building-linux.md) 的构建说明。

通过 Winget、Scoop、Homebrew 或 Linux 软件仓库分发的上游 AyuGram 安装包，参见
[上游下载说明](https://github.com/AyuGram/AyuGramDesktop#downloads)。

## 继承自 AyuGram 的功能

- 可配置的幽灵模式
- 已删除和已编辑消息的历史记录，含防撤回
- 字体与外观自定义
- 主播模式
- 本地 Telegram Premium 外观
- 消息翻译
- macOS 上通过用力点击实现媒体预览与快捷反应

共有功能参见 [AyuGram 文档](https://docs.ayugram.one/desktop/)。

<details>
  <summary>预览</summary>
  <table>
    <tr>
      <td><img src='.github/demos/demo1.png' width='268' alt='Preferences'></td>
      <td><img src='.github/demos/demo2.png' width='268' alt='AyuGram Options'></td>
      <td><img src='.github/demos/demo3.png' width='268' alt='Message Filters'></td>
    </tr>
    <tr>
      <td><img src='.github/demos/demo4.png' width='268' alt='Appearance'></td>
      <td><img src='.github/demos/demo5.png' width='268' alt='Chats'></td>
    </tr>
  </table>
</details>

## 致谢

### Telegram 客户端

- [AyuGram Desktop](https://github.com/AyuGram/AyuGramDesktop)
- [Telegram Desktop](https://github.com/telegramdesktop/tdesktop)
- [Kotatogram](https://github.com/kotatogram/kotatogram-desktop)
- [64Gram](https://github.com/TDesktop-x64/tdesktop)
- [Forkgram](https://github.com/forkgram/tdesktop)
- [Nnngram](https://github.com/NextAlone/Nnngram)，提供用户 ID 与注册日期参考点

### 库

- [JSON for Modern C++](https://github.com/nlohmann/json)
- [SQLite](https://github.com/sqlite/sqlite)
- [sqlite_orm](https://github.com/fnc12/sqlite_orm)
- [androidx sources](https://github.com/androidx/androidx)

### 图标

- [Solar Icon Set](https://www.figma.com/community/file/1166831539721848736)

### 机器人

- [TelegramDB](https://t.me/tgdatabase)，用于按 ID 查询用户名，免费内联模式已于
  2026 年 4 月 2 日关闭
