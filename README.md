## 概要
このリポジトリは、サークルfuzziliaがコミックマーケット参加に合わせて作成中のデジタルお絵かき用キー入力デバイス、通称左手デバイスの基板です。
対象のSoCはnRF52840で、特にSeeed XIAO BLE(Sence)開発ボードに合わせて実装しています。

## 開発環境構築
このプロジェクトを確認・開発する上で必要な開発環境の構築方法について下記に示します。

### KiCad のインストール
この基板はKiCad を用いて開発しています。  

- 本家からのインストール
https://kicad-pcb.org/

上記ページよりバージョン5系をダウンロードし、インストールをします。

- winget でのインストール
https://winget.run/pkg/KiCad/KiCad

Windows 環境ではwinget コマンドでインストールすることも可能です。

- Chocolatey でのインストール
https://chocolatey.org/packages/kicad

Windows 環境ではChocolatey のパッケージからインストール可能です。Chocolatey をインストール済みであれば上記ページのコマンドを用いてインストールできます。

### ライブラリのダウンロード
https://www.kicad.org/libraries/download/

KiCad 6 では本体のインストールとともにその時点での各種パーツライブラリの最新が手に入るようです。グローバルのものについては規定の設定のまま使用しています。
また、それぞれのパーツは上記ダウンロードのページから辿れるリンクに最新のデータがあるので、必要があればそれも利用します。

### その他ライブラリについて
ライセンスの問題で各自必要なライブラリをダウンロードして配置してください。

- RP2040
https://www.snapeda.com/parts/RP2040/Raspberry%20Pi/view-part/

```
lib
├ RP2040
│ ├ RP2040.pretty
│ │ └ QFN40P700X700X90-57N.kicad_mod
│ ├ RP2040.lib
│ └ RP2040.step
└
```

## ディレクトリ構成について
### sh-circuit-nrf52-v2
本番用の基板データです。

## LICENSE
MIT
