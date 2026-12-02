# T5 E-Reader Firmware 日本語対応版

LILYGO [H716] T5-4.7inch S3 e-paper touch (V2.4) 用の EPUB リーダーファームウェア
[ yetisoldier/t5-ereader-firmware ](https://github.com/yetisoldier/t5-ereader-firmware)
(v0.4.5) に、日本語表示対応を加えたフォークです。
青空文庫の 日本語EPUB を読むことを目的にしています。

eBook Reader っぽくするためのケース(外装) は 3Dプリンタ用のデータが用意してあります

Simple case for LilyGO T5 e-Paper 4.7" ESP32-S3 Board [H716] ; eBook version
https://www.thingiverse.com/thing:7429803


## 特徴

- **日本語表示**: 16×16 ドットフォント efont による日本語描画（文字サイズ連動で 1〜3 倍に拡大）
- **禁則処理**: 行頭禁則（ぶら下げ）と行末の開き括弧（追い出し）に対応した、文字単位の折り返し
- **ルビの簡易表示**: ルビは `親文字[ルビ]` の形で本文中に表示（例: 忖度[そんたく]）
- **補完フォント**: efont 未収録の JIS 第3・第4水準や旧字 274 字を補完。
  青空文庫（寺田寅彦 303 冊・約 448 万字）で実測し、BMP 内の欠字ゼロを確認
- **BMP 外の文字への対応**: 異体字は通常の漢字に置き換えて表示
  （𩜙→饒、𢌞→廻、𪘂→齧）。対応字のない文字は ※（糸＋旨） のような
  青空文庫式の注記で表示
- **挿絵表示**: EPUB 内の JPEG / PNG 画像をそのまま表示
- **蔵書 512 冊対応**: ライブラリの上限を 100 冊から 512 冊に拡大し、
  メタデータキャッシュも高速化（起動時の全冊スキャンを回避）
- **ディープスリープの省電力化**: タッチコントローラや SD・I2C・シリアルを
  停止し、待機電流の削減を図った

## 動作環境

- LILYGO T5-4.7inch S3 e-paper touch (V2.4)
- microSD カード（FAT32）
- ビルド環境: VS Code + PlatformIO

## 使い方

1. このリポジトリを clone するか、ZIP を展開する
   ...そのままだと include/config.h は無くて、 config.h.example があります
   config.h にしてビルドできるかどうか、試してみてください
3. VS Code でフォルダを開く（PlatformIO 拡張機能が必要）
4. ビルド: `pio run -e lilygo-t5-47-s3`
   書き込み: `pio run -e lilygo-t5-47-s3 -t upload`
5. microSD の `/books` フォルダに `.epub` ファイルを入れ、本体に挿して起動する

`include/config.h` は同梱済みです。Wi-Fi アップロード機能を使う場合だけ、
自宅の SSID / パスワードに書き換えてください。

> **注意**: 本文の取り出し方法やフォントを変更したファームウェアに
> 更新した後は、SD の `/books/.linecache` を削除してから本を開いてください。
> 古い折り返しキャッシュが残っていると、変更が反映されません。

## EPUB の入手先

- [提灯書庫](https://kyukyunyorituryo.github.io/bookshelf/)（青空文庫 EPUB の書庫）
- [青空文庫](https://www.aozora.gr.jp/)

## 主な変更点（元ファームウェアとの差分）

| 対象ファイル | 変更 |
|---|---|
| `src/display.cpp` / `.h` | efont による日本語描画モードを追加。整数倍拡大（XS/S=1倍、M/ML=2倍、L=3倍）。グリフ検索は二分探索化。欠字は ※ で表示 |
| `src/efont*.h` | efont 本体（tanakamasayuki/efont）。日本語フル 10,835 字 / 約 368KB |
| `src/efontSuppl.h` | 補完フォント（274 字）。Noto Serif CJK JP から生成 |
| `src/reader.cpp` / `.h` | 文字単位の折り返し、禁則処理、全角スペース字下げ |
| `src/epub.cpp` | ルビの `[ ]` 化、外字画像の ※ 代替、BMP 外文字の置換 |
| `src/settings.*` | フォント設定に JP efont を追加（Sans → Serif → JP efont） |
| `src/library.cpp` / `include/config.h` | `MAX_BOOKS` 100 → 512。メタデータキャッシュ 8KB → 96KB |
| `src/main.cpp` / `src/touch.*` | ディープスリープ時の省電力化 |

## 実機での確認状況

LILYGO T5-4.7inch S3 (V2.4) 実機で確認済み:

- 日本語表示、禁則処理、ルビ表示、挿絵表示
- 寺田寅彦 303 冊のライブラリ表示
- ディープスリープ → 上ボタンで復帰 → ライブラリから本を開く動作
- BMP 外文字の置換表示（例:「軽井沢」の饒舌）

ディープスリープ中の待機電流は microSD カードの種類に大きく依存します
（カード自体の待機電流はソフトウェアでは止められません）。

## ライセンスとクレジット

- 本体ファームウェア: MIT License（`LICENSE` ファイル参照）
  Copyright (c) 2026 Eric Antonson / Yeti Wurks LLC
- efont: フォントデータのライセンスは `docs/efont-licence/` を参照
- 補完フォント（`src/efontSuppl.h`）: Noto Serif CJK JP / Noto Serif 由来、
  SIL Open Font License 1.1
- ビルド時に取得されるライブラリ（LilyGo-EPD47 = GPLv3 他）を含む
  一覧は [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) を参照


## 謝辞

元ファームウェアの作者 yetisoldier 氏、efont の tanakamasayuki 氏、
そして青空文庫と提灯書庫のボランティアの皆さまに感謝します。
