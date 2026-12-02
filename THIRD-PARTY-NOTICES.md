# ライセンスとクレジット表記

このプロジェクトは、オープンソースの電子書籍リーダーファームウェア
「T5 E-Reader Firmware」を日本語表示に対応させた改造版です。
公開・再配布の際は、このファイルを一緒に含めてください。
含まれるコンポーネントごとにライセンスが異なります。

日本語化の変更部分（efont 描画、禁則処理、ルビの簡易表示、外字の置き換え等）
: © 2026 Abe（公開時はお使いの名前・ハンドルに書き換えてください）

---

## 1. 本体ファームウェア: T5 E-Reader Firmware

- リポジトリ: https://github.com/yetisoldier/t5-ereader-firmware
- ライセンス: MIT License
- Copyright (c) 2026 Eric Antonson / Yeti Wurks LLC

```text
MIT License

Copyright (c) 2026 Eric Antonson / Yeti Wurks LLC

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

（プロジェクトルートの `LICENSE` ファイルが正式なライセンス文です）

---

## 2. 日本語フォント描画: efont

- ライブラリ: https://github.com/tanakamasayuki/efont （Masayuki Tanaka）
- フォントデータ: /efont/ The Electronic Font Open Laboratory の
  「efont-unicode-bdf」に由来します。これは東雲フォント、ETL フォント、
  Baekmuk フォント、ucs-fonts（Public Domain）など、複数のビットマップ
  フォントを合成したもので、各フォントのライセンス文書は efont
  リポジトリの `licence/` フォルダに収録されています。
- 本プロジェクトの `src/efont*.h` にはこのフォントデータが含まれます。
  再配布の際は、efont リポジトリの `licence/` フォルダ一式も併せて
  含めるか、その場所へのリンクを明示してください。

---

## 3. 補完フォント: src/efontSuppl.h

efont に収録されていない文字のために生成した 16×16 ビットマップ
グリフ集です。以下のフォントからレンダリングして作成しました。

- Noto Serif CJK JP: © 2017-2023 Adobe (http://www.adobe.com/)
- Noto Serif: Copyright 2015 Google LLC. All Rights Reserved.
- ライセンス: SIL Open Font License, Version 1.1（全文を末尾に収録）
- "Noto" は Google Inc. の商標です。本補完フォントは Noto の名称では
  配布されません。
- この補完フォント部分は OFL 1.1 の条件で提供されます
  （フォント単体での販売はできません）。

---

## 4. ビルド時に取得されるライブラリ

以下はこの ZIP には含まれませんが、PlatformIO がビルド時に取得し、
ビルド済みファームウェア（firmware.bin）にリンクされます。
バイナリを配布する場合は各ライセンスの条件が及びます。

| ライブラリ | ライセンス | 備考 |
|---|---|---|
| LilyGo-EPD47 (Xinyuan-LilyGO) | **GNU GPL v3** | E-paper ドライバ。バイナリ配布時は対応ソースの提供が必要（本プロジェクトのソース一式を併せて公開することで満たせます） |
| SensorLib (lewisxhe) | MIT | |
| ArduinoJson (bblanchon) | MIT | |
| JPEGDEC (bitbank2) | Apache License 2.0 | |
| PNGdec (bitbank2) | Apache License 2.0 | |
| tinyxml2 (leethomason) | zlib License | |
| QRCode (ricmoo) | MIT | |
| Button2 (Lennart Hennigs) | MIT | SensorLib 経由 |

このほか、Arduino core for ESP32 / ESP-IDF（Espressif）のコードが
ファームウェアに含まれます（Apache License 2.0 / LGPL 等）。

---

## 5. テスト用 EPUB の文章について

確認用テスト EPUB（missing-glyph-test.epub）に引用した寺田寅彦の文章は、
著作権の保護期間が満了しています（パブリックドメイン）。
テキストは青空文庫（https://www.aozora.gr.jp/）の公開テキスト、および
提灯書庫（https://kyukyunyorituryo.github.io/bookshelf/）の EPUB を
参照しました。

---

## 付録: SIL Open Font License Version 1.1 全文

（次ページ以降に全文を収録。第3項の補完フォントに適用されます）

```text
-----------------------------------------------------------
SIL OPEN FONT LICENSE Version 1.1 - 26 February 2007
-----------------------------------------------------------

PREAMBLE

The goals of the Open Font License (OFL) are to stimulate worldwide
development of collaborative font projects, to support the font
creation efforts of academic and linguistic communities, and to provide
a free and open framework in which fonts may be shared and improved in
partnership with others.

The OFL allows the licensed fonts to be used, studied, modified and
redistributed freely as long as they are not sold by themselves. The
fonts, including any derivative works, can be bundled, embedded,
redistributed and/or sold with any software provided that any reserved
names are not used by derivative works. The fonts and derivatives,
however, cannot be released under any other type of license. The
requirement for fonts to remain under this license does not apply to
any document created using the fonts or their derivatives.

DEFINITIONS

"Font Software" refers to the set of files released by the Copyright
Holder(s) under this license and clearly marked as such. This may
include source files, build scripts and documentation.

"Reserved Font Name" refers to any names specified as such after the
copyright statement(s).

"Original Version" refers to the collection of Font Software components
as distributed by the Copyright Holder(s).

"Modified Version" refers to any derivative made by adding to,
deleting, or substituting -- in part or in whole -- any of the
components of the Original Version, by changing formats or by porting
the Font Software to a new environment.

"Author" refers to any designer, engineer, programmer, technical writer
or other person who contributed to the Font Software.

PERMISSION & CONDITIONS

Permission is hereby granted, free of charge, to any person obtaining a
copy of the Font Software, to use, study, copy, merge, embed, modify,
redistribute, and sell modified and unmodified copies of the Font
Software, subject to the following conditions:

1) Neither the Font Software nor any of its individual components, in
Original or Modified Versions, may be sold by itself.

2) Original or Modified Versions of the Font Software may be bundled,
redistributed and/or sold with any software, provided that each copy
contains the above copyright notice and this license. These can be
included either as stand-alone text files, human-readable headers or
in the appropriate machine-readable metadata fields within text or
binary files as long as those fields can be easily viewed by the user.

3) No Modified Version of the Font Software may use the Reserved Font
Name(s) unless explicit written permission is granted by the
corresponding Copyright Holder. This restriction only applies to the
primary font name as presented to the users.

4) The name(s) of the Copyright Holder(s) or the Author(s) of the Font
Software shall not be used to promote, endorse or advertise any
Modified Version, except to acknowledge the contribution(s) of the
Copyright Holder(s) and the Author(s) or with their explicit written
permission.

5) The Font Software, modified or unmodified, in part or in whole, must
be distributed entirely under this license, and must not be distributed
under any other license. The requirement for fonts to remain under this
license does not apply to any document created using the Font Software.

TERMINATION

This license becomes null and void if any of the above conditions are
not met.

DISCLAIMER

THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF COPYRIGHT, PATENT, TRADEMARK, OR OTHER RIGHT. IN NO EVENT SHALL THE
COPYRIGHT HOLDER BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
INCLUDING ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM
OTHER DEALINGS IN THE FONT SOFTWARE.
```
