# EdgeTX Pocket 燈色與動畫版

**繁體中文** | [English](README.en.md)

**不看螢幕，看燈色就知道有沒有連上、訊號好不好、是哪一種警告。**
這是 [EdgeTX](https://github.com/EdgeTX/edgetx) **v2.12.6** 的個人修改版，只支援 **RadioMaster Pocket**。

| 開機 | 關機 | 警告 |
|:---:|:---:|:---:|
| ![開機動畫](docs/pocket/startup.gif) | ![關機動畫](docs/pocket/shutdown.gif) | ![警告圖示](docs/pocket/warning.png) |

<sub>以上是模擬畫面，不是實機照片。</sub>

## 和官方版差在哪裡

| | 官方 2.12.6 | 這個 fork |
|---|---|---|
| 連線狀態 | 燈不變色 | 已連線、訊號偏低、嚴重偏低、斷線各有燈色 |
| 警告 | 全部紅燈 | 油門、開關、一般警示、關機分成四種燈色 |
| 開機畫面 | 星形 logo | EDGE▶TX 加上跑步的小 Claude |
| 關機畫面 | 睡臉 | 小 Claude 揮手說「再見」 |
| 警告圖示 | 手掌 | 菱形驚嘆號 |
| 混控、發射、ELRS | | **沒有修改** |

## 燈色對照

| 燈色 | 平常 | 出現警告畫面時 |
|---|---|---|
| 🔵 藍 | 開機中 | |
| ⚪ 白 | 待機，還沒連線 | |
| 🟡 黃 | **已連線，訊號正常** | |
| 🩵 青 | 訊號偏低 | 關機確認 |
| 🔴 紅 | 訊號嚴重偏低 | 油門不在最低 |
| 🟣 洋紅 | 連上後斷線 | 一般警示 |
| 🟢 綠 | | 開關位置不符 |
| ⚫ 熄滅 | 已關機 | |

- 同時發生時，警告的燈色優先於連線狀態。
- 訊號變差立刻變色，變好要穩定 1 秒才變回來。
- 偏低和嚴重偏低的門檻，用的是模型裡的遙測警報設定。

> [!WARNING]
> **綠燈的意思和官方版不同。** 官方版的綠燈是正常，這裡的綠燈是「開關位置不符」。

## 安裝

> [!IMPORTANT]
> 只能燒進 RadioMaster Pocket。第一次測試請先拆槳。這是個人專案，風險自負。

1. 備份整張 SD 卡。
2. 用 [EdgeTX Buddy](https://buddy.edgetx.org) 把遙控器升級到官方 **v2.12.6**，確認一切正常。
3. 到 [Releases](https://github.com/AdevLog/edgetx/releases) 下載 `.bin`，放進 SD 卡的 `FIRMWARE` 資料夾，然後關機、拔掉 USB。
4. 把電源鍵左右兩顆微調鍵同時往內按住，再按住電源鍵。幾秒後**全部放開**，就會出現選單。
5. 選 **Write Firmware**，選剛才的檔案，長按確認。

**想換回官方版：** 用 EdgeTX Buddy 重新燒官方 v2.12.6，模型和設定會留在 SD 卡裡。

## 目前狀態

| 項目 | 狀態 |
|---|---|
| 待機、已連線、斷線、油門警告、關機的燈色 | 實機測試正常 |
| 一般警示、開關位置不符、訊號偏低、訊號嚴重偏低的燈色 | 尚未實機測試 |
| 關機動畫、警告圖示 | 實機測試正常 |
| 開機動畫 | **已知問題：** 可能不到 1 秒就提早結束，不影響操作 |
| 實際飛行 | 尚未測試 |

韌體只剩約 1 KB 空間（上限 512 KB），要再加功能就得先騰出空間。

## 自己換顏色

1. Fork 這個專案，並在自己的 fork 啟用 Actions。
2. 修改 [`radio/src/status_led_colors.h`](radio/src/status_led_colors.h)，這是唯一要改的檔案。三原色各自只能開或關，所以 RGB 的每一段只能填 `00` 或 `FF`。
3. 推上 `pocket-custom` 分支，GitHub Actions 會自動編譯，完成後在該次執行的 Artifacts 下載 `firmware-pocket`。

<details>
<summary><b>改了哪些檔案</b></summary>

以下都在 `radio/src/`。完整差異：[v2.12.6...pocket-custom](https://github.com/AdevLog/edgetx/compare/v2.12.6...pocket-custom)

| 檔案 | 用途 |
|---|---|
| `status_led_colors.h` | 狀態和顏色的對照表 |
| `status_led.cpp`、`status_led.h` | 判斷狀態和優先順序 |
| `edgetx.h`、`edgetx.cpp`、`switches.cpp` | 標示警告種類，定時更新燈色 |
| `telemetry/telemetry.cpp` | 換模型或重設遙測時清除連線紀錄 |
| `boards/generic_stm32/led_driver.cpp`、`targets/taranis/board.cpp`、`board.h` | 點亮混合色 |
| `gui/128x64/claude.cpp`、`claude.h` | 畫小 Claude |
| `gui/128x64/splash.cpp`、`startup_shutdown.cpp`、`gui/common/stdlcd/splash.cpp` | 播放開關機動畫 |
| `bitmaps/128x64/` | 開機、警告、「再見」的圖 |

另外新增 `.github/workflows/build_pocket.yml`，只編譯 Pocket。

</details>

<details>
<summary><b>分支說明</b></summary>

| 分支 | 內容 |
|---|---|
| `pocket-custom` | 這個 fork 的修改，以官方 v2.12.6 為基礎 |
| `claude/` 開頭 | 開發過程的工作分支，可以忽略 |
| `main`、`2.12` 和其他分支 | 從官方複製來的，沒有修改 |

</details>

## 致謝與授權

- 韌體本體來自 [EdgeTX](https://github.com/EdgeTX/edgetx) 和它的貢獻者。一般操作請看 [EdgeTX 官方手冊](https://manual.edgetx.org)。
- 授權和 EdgeTX 相同，為 [GPL v2](LICENSE)。
- 本專案由 [AdevLog](https://github.com/AdevLog) 和 [Claude](https://claude.com)（Anthropic 的 AI）協作：AdevLog 負責需求、設計決定和實機測試，Claude 參與撰寫程式和文件。
- 這個 fork 有問題請不要回報給 EdgeTX 官方。本專案和 EdgeTX、RadioMaster、Anthropic 都沒有隸屬關係。
