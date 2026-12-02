# DC_dbglog

KallistiOS（KOS）の `dbglog()` を使って、ログをレベルごとに出し分けるドリームキャスト用のサンプルプログラムです。
`dbglog_set_level()` でレベルを切り替えたときの違いと、`DBG_SOURCE()` を使ったモジュールごとのログの出し分けを、画面で確認できます。

解説記事: https://massie0414.com/index.php/retro_game_production/dreamcast/18370/

## 動作環境

- 開発環境: [DreamSDK](https://dreamsdk.org/)（`C:\DreamSDK` にインストール）
- エミュレーター: [Flycast](https://github.com/flyinghead/flycast)（`C:\flycast\flycast.exe`）

## ファイル構成

| ファイル | 内容 |
|---|---|
| `main.c` | サンプルプログラム本体 |
| `Makefile` | KOS用のMakefile（`make run` でFlycastを起動） |
| `build.bat` | DreamSDKの環境で `make` を実行するバッチファイル |

## ビルド

コマンドプロンプトやPowerShellから `build.bat` を実行します。成功すると `dbglog.elf` が作成されます。

```
build.bat
```

引数はそのまま `make` に渡されます。

```
build.bat clean
build.bat run
```

DreamSDK Shellの中であれば、`make` と `make run` でも同じことができます。

## 実行

FlycastにELFファイルを渡して起動します。

```
C:\flycast\flycast.exe dbglog.elf
```

`build.bat run` を使うと、ビルドしてそのままFlycastで起動できます。

## 操作方法

| ボタン | 動作 |
|---|---|
| A | 次のページへ（最後のページの次は最初に戻る） |
| START | 終了 |

Flycastをキーボードで操作する場合、Aボタンは X キーです。一瞬だけ押すと反応しないことがあるので、少し長めに押してください。

## 画面の内容

| ページ | 内容 | 表示されるレベル |
|---|---|---|
| 1 | 起動直後の既定レベル `DBG_INFO`（5） | 0〜5（DEBUGとKDEBUGは出ない） |
| 2 | `dbglog_set_level(DBG_WARNING)` | 0〜3 |
| 3 | `dbglog_set_level(DBG_MAX)` | 0〜7 すべて |
| 4 | `dbglog_set_level(DBG_DISABLED)` | 何も出ない |
| 5 | `DBG_SOURCE()` によるモジュールごとの出し分け | 定義したモジュールは常に出る。未定義のモジュールは `DBG_MAX` のときだけ出る |

## 補足

- このKOSでは `dbglog()` は関数ではなくマクロで、レベルを確認してから `printf()` を呼んでいます。
- 出力は通常シリアル（または dcload）に送られるため、Flycastの画面には表示されません。このサンプルでは `dbgio_dev_select("fb")` で出力先を画面に切り替えています。シリアルに出力したい場合は、`main()` の先頭にあるこの1行を削除してください。
- `-DDBGLOG_DISABLED` を付けてコンパイルすると、`dbglog()` の呼び出しがコンパイル時に取り除かれます。
