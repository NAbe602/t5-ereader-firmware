# T5 E-Reader Firmware 日本語対応版 (efont 組み込み)

LILYGO [H716] T5-4.7inch S3 e-paper touch (V2.4) 用 EPUB リーダー
`yetisoldier/t5-ereader-firmware` (v0.4.5) に、日本語表示対応を加えたものです。

eBook Reader っぽくするためのケース(外装) は 3Dプリンタ用のデータが用意してあります

Simple case for LilyGO T5 e-Paper 4.7" ESP32-S3 Board [H716] ; eBook version
https://www.thingiverse.com/thing:7429803

## 使い方 (Windows / VS Code + PlatformIO)

1. このフォルダを `D:\usr\EPUBREADER` に配置する
2. VS Code でこのフォルダを開く (PlatformIO 拡張機能が必要)
3. 初回はライブラリとツールチェーンのダウンロードで数分かかる
4. 左下の ✓ (Build) でビルド、→ (Upload) で実機へ書き込み
   - コマンドラインなら: `pio run -e lilygo-t5-47-s3` / `pio run -e lilygo-t5-47-s3 -t upload`
5. microSD (FAT32) の `/books` に `.epub` を入れ、本体に挿して起動する

`include/config.h` は同梱済みです (Wi-Fi アップロード機能を使う場合だけ、
自宅の SSID / パスワードに書き換えてください)。

## 日本語対応の内容

| 対象ファイル | 変更 |
|---|---|
| `src/display.cpp` / `.h` | efont (16×16 ドットフォント) による日本語描画モードを追加。整数倍拡大 (サイズ XS/S=1倍、M/ML=2倍、L=3倍)。グリフ検索は二分探索化。欠字は最後の手段として ※ (青空文庫の外字マーカー) で表示 |
| `src/efont*.h` | efont 本体 (tanakamasayuki/efont)。`efontEnableJa.h` = 日本語フル 10,835字 / 約368KB |
| `src/efontSuppl.h` | 補完フォント (274字)。efont 未収録の JIS 第3・第4水準や旧字を、Noto Serif CJK JP から生成したグリフで補う。青空文庫 (寺田寅彦 303冊・448万字) で実測し、BMP 内の欠字ゼロを確認 |
| `src/reader.cpp` / `.h` | 日本語段落の折り返しを文字単位に変更し、禁則処理 (行頭禁則はぶら下げ、行末の開き括弧は追い出し) と全角スペース字下げを実装 |
| `src/epub.cpp` | ルビを `親文字[ルビ]` 形式に変換 (`<rt>` を `[ ]` 化、`<rp>` は除去)。外字画像 (class="gaiji") は挿絵と誤認しないよう `※` で代替。BMP 外の文字は通常の漢字に置換 (𩜙→饒、𢌞→廻、𪘂→齧)、対応字のない1字は ※（糸＋旨） の注記式で表示 |
| `src/settings.*` | 設定に `jpFont` を追加 (デフォルト ON)。設定画面の Font Family で Sans → Serif → JP efont を切り替え可能 |
| `src/library.cpp` / `include/config.h` | 蔵書の上限 `MAX_BOOKS` を 100 → 512 に拡大。ライブラリのメタデータキャッシュを 8KB → 96KB に拡大 (303冊では 8KB に収まらず、毎回全冊スキャンになっていた) |
| `src/main.cpp` / `src/touch.*` | ディープスリープ時の省電力化 (タッチコントローラのスリープ、SD・I2C・シリアルの停止、RTC メモリのパワーダウン) |
| 挿絵 | 既存の inline image 機能 (JPEG/PNG) がそのまま動作するので無改造 |

フォントを軽くしたい場合は `src/display.cpp` の
`#include "efontEnableJa.h"` を `efontEnableJaMini.h` (4,107字 / 約140KB) に
変えてください。ただし青空文庫の旧字では欠字 (□) が増えます。

## 実機での確認状況

LILYGO T5-4.7inch S3 (V2.4) 実機で確認済み:

- 日本語表示、禁則処理、ルビの `親文字[ルビ]` 表示、挿絵表示
- 寺田寅彦 303冊のライブラリ表示 (512冊対応後)
- ディープスリープ → 上ボタンで復帰 → ライブラリから本を開く動作
- BMP 外文字の置換表示 (例: 軽井沢の「饒舌」)

## 注意事項

- 本文の取り出し方法やフォントを変えた後は、SD の `/books/.linecache`
  を削除してから本を開き直してください (古いキャッシュが残っていると
  変更が反映されません)。
- ディープスリープ中の待機電流は microSD カードの種類に大きく依存
  します (カード自体の待機電流はソフトウェアでは止められません)。
- ベースライン位置 (display.cpp の `JP_ASCENT = 14`) は実機の見た目で
  微調整できます。

## ライセンス

- 本体ファームウェア: MIT (LICENSE ファイル参照、yetisoldier/t5-ereader-firmware)
- efont: フォントデータのライセンスは `docs/efont-licence/` を参照
- 補完フォント (efontSuppl.h): Noto Serif CJK JP / Noto Serif 由来、
  SIL Open Font License 1.1
- その他のコンポーネントを含む一覧は `THIRD-PARTY-NOTICES.md` を参照

## 同梱のビルド済みファームウェア

`firmware_jp_built.bin` は、こちらでビルド確認に使った成果物そのものです
(Flash 使用量 46.9% = 1,966,149 / 4,194,304 バイト、PlatformIO ビルド成功)。
esptool 等でそのまま書き込むこともできますが、通常はプロジェクトを
ビルドして Upload する方法を推奨します。
