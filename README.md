# イージーなんていわせない

**C++ / raylib で個人開発している、謎解き要素のある2D横スクロールアクションゲームです。**

プレイヤーの予想を裏切る罠や、ギミックの使い方を考える謎解きを組み合わせています。失敗してもすぐに再挑戦できるようにし、死亡原因に応じたおじさんのセリフなど、失敗そのものも楽しめるゲームを目指しています。

ゲーム本編に加えて、ステージを制作・編集するための独自エディタも開発しています。ステージの調整に毎回コードを書き換える必要がないようにすることと、ギミックが増えても管理しやすい設計にすることを重視しています。

| 項目 | 内容 |
| --- | --- |
| 開発期間 | 2026年1月3日〜（開発継続中） |
| 開発人数 | 個人開発 |
| 言語 | C++20 |
| ライブラリ | raylib |
| 開発環境 | Windows / Visual Studio 2026 / MSVC |
| 配布版 | v1.7 |
| 対応環境 | Windows（64bit配布版） |

**[ゲームをダウンロード（v1.7）](https://github.com/tahayuu/2Dgame_1_new/releases/download/v1.7/EasyNanteIwasenai_1.7.zip)** ｜ [リリース一覧](https://github.com/tahayuu/2Dgame_1_new/releases) ｜ [開発履歴](https://github.com/tahayuu/2Dgame_1_new/commits/main/) ｜ [技術メモ](2Dgame_1/Docs/memo.txt)

## 紹介映像・プレイ画面


<img src="docs/media/title.jpg" alt="イージーなんていわせないのタイトル画面" width="720">



### ゲーム紹介映像（2分36秒）

https://github.com/user-attachments/assets/2646fb26-6924-4371-941f-016991a06e4c

### ゲームプレイ

通常の足場に見える場所にも罠が仕掛けられており、失敗を通して攻略方法を考えていくゲームです。

<img src="docs/media/gameplay.gif" alt="森林ステージのアクションと死亡演出" width="720">

### ステージエディタ

ゲーム内でギミックを配置し、編集した内容をすぐにプレイして確認できます。

<img src="docs/media/editor.gif" alt="ステージ編集からテストプレイへの切り替え" width="720">

### おじさんの演出

プレイ中のイベントや死亡時のリアクションを通して、失敗も楽しめるようにしています。

<img src="docs/media/gameplay-event.jpg" alt="工場ステージでのおじさんの演出" width="720">

## ゲームの特徴

- トゲや移動床、鉄球、重力反転などを使ったアクション
- ギミックの性質や組み合わせを利用する謎解き
- 死亡原因に応じて変化するセリフと演出
- リスポーン地点・中間地点による再挑戦
- ゲーム内から切り替えられるステージエディタ

## 技術的に力を入れていること

### 1. データ駆動型のステージ制作

ステージを作るたびにC++の初期配置を編集していた方法を見直し、配置情報やパラメータを外部データとして扱う仕組みを導入しました。

エディタではオブジェクトの位置、大きさ、移動速度、移動距離、発動条件に使う値などを設定できます。配置データはCSVとして保存し、読み込み時にゲーム実行用のデータに変換します。

```mermaid
flowchart TD
    A["StageEditor：配置・編集"] --> B["PlacedObject / PlacedEnemy"]
    B -->|保存| C["CSV"]
    B -->|保存| J["JSON（出力のみ）"]
    C -->|読み込み| B
    B -->|EditorExportToStage| F["GimmickFactory"]
    F --> D["Stage / EnemyManager"]
    D --> E["更新・当たり判定・描画"]
    D --> G["GimmickAdapter"]
    G -->|EditorImportFromStage| A
```

この仕組みにより、既存ギミックの配置や設定値は再ビルドせずに調整できます。新しい種類の挙動を追加するときはC++側の実装が必要です。

2026年12月14日時点で、エディタの `EditorObjectType` に61個の列挙値を定義しています（敵・装飾・旧形式互換用の項目も含む）。

主なコード：[StageEditor.h](2Dgame_1/Editor/StageEditor.h) / [StageEditorIO.cpp](2Dgame_1/Editor/StageEditorIO.cpp)

### 2. 独自ステージエディタ

編集とテストプレイを同じ実行ファイル内で行えるようにしています。

1. プレイ中に V キーでエディタへ切り替える
2. ギミックを配置し、パラメータを調整する
3. Ctrl+S で配置データを保存する
4. V キーで編集内容を反映し、テストプレイする

配置・削除、グリッド調整、カメラ移動、拡大縮小、コピー、貼り付け、画像差し替え、回転、反転に対応しています。敵の種類や巡回範囲なども設定できます。

保存とテストプレイは別操作です。保存せずに V / F1 で編集内容を試すこともできます。

### 3. ギミック管理のリファクタリング

ギミックの種類が増えるにつれて、配置数、現在の状態、初期状態、リセット処理を種類ごとに管理する必要があり、似た処理が多くなりました。

そこでテンプレートクラス `GimmickGroup<T, N>` を作成し、固定容量の配列、配置数、初期状態を一つのクラスにまとめました。

```cpp
GimmickGroup<TouchBreakBlock, MAX_PLATFORMS> touchBreakBlocks;
GimmickGroup<FallingPlatform, MAX_FALLING> fallingPlatforms;
GimmickGroup<RotatingBall, MAX_HAZARDS> rotatingBalls;
```

異なる型のグループも共通の操作で扱えるよう、純粋仮想関数を持つ `IGimmickGroup` を導入しています。

```cpp
class IGimmickGroup {
public:
    virtual ~IGimmickGroup() = default;
    virtual void Reset() = 0;
    virtual void Clear() = 0;
    virtual void SaveInitialState() = 0;
};
```

```mermaid
classDiagram
    class IGimmickGroup {
        <<interface>>
        +Reset()
        +Clear()
        +SaveInitialState()
    }
    class GimmickGroup~T,N~ {
        -objects
        -initialObjects
        -count
        +Add()
        +Get()
        +GetInitial()
        +Size()
    }
    IGimmickGroup <|.. GimmickGroup
    Stage *-- GimmickGroup : 型別に保持
```

| 以前の管理方法 | 現在の管理方法 |
| --- | --- |
| 型ごとに配列と個数を定義 | GimmickGroup にまとめる |
| 初期状態のコピーを個別に記述 | Add / SaveInitialState で管理 |
| リセット・クリアを個別に呼び出す | IGimmickGroup 経由で一括処理 |
| 配列に直接アクセス | Get / GetInitial を使って参照 |

現在は39グループを一括クリアの対象として登録し、そのうち24グループを StageReset の共通リセット処理に登録しています。危険物などの一部は別のリセット処理で管理しています。未移行のギミックも残っているため、既存挙動を確認しながら段階的に進めています。

さらに、ギミック固有の処理をそれぞれの型へ移すために、壊れるブロック用の `IBreakable`、移動床用の `IMovingPlatform`、危険物用の `IHazard` を導入しています。

主なコード：[GimmickGroup.h](2Dgame_1/Stage/GimmickGroup.h) / [IGimmickGroup.h](2Dgame_1/IGimmickGroup.h) / [Stage.cpp](2Dgame_1/Stage/Stage.cpp) / [GameObjects.h](2Dgame_1/Stage/GameObjects.h)

### 4. ギミックの生成・逆変換の責務分離

ギミックの増加に伴い、StageEditorIOに集中していた生成・設定復元処理を分離しました。

| クラス | 責務 |
| --- | --- |
| StageEditorIO | ファイル入出力・データ連携・スイッチの対応付け |
| GimmickFactory | PlacedObjectからギミックを生成・登録 |
| GimmickAdapter | ギミックからPlacedObjectを復元 |
| GimmickGroup | 型別の容量・個数・初期状態の管理 |

生成・逆変換は57種類に対応し、連動するSwitchButtonの復元も実装しています。旧配列の変換も分離しましたが、全種類をGimmickGroup化したわけではありません。

```cpp
GimmickFactory::AddToStage(o, stage);
ed.objects.push_back(
    GimmickAdapter::ToPlacedObject(s.touchBreakBlocks.GetInitial(i)));
```

通常の生成用switchをFactoryへ集約し、逆変換にはオーバーロードと関数テンプレートを活用しました。初期状態を参照することで、テストプレイ中の状態変化が配置データへ混入することを防ぎやすくしています。SpikeBouncerとElevatorの二重登録も修正しました。

StageEditorIO.cppの物理行数は1018行から634行へ減少（384行、約37.7%）。比較対象は6d3ef3eと421e71bで、空行・コメントを含みます。別ファイルへの処理移動を含むため、全体のコード量や処理時間の削減率ではありません。

主なコード：[GimmickFactory.cpp](2Dgame_1/GimmickFactory.cpp) / [GimmickAdapter.cpp](2Dgame_1/GimmickAdapter.cpp)

### 5. ギミックの挙動と見た目を分離

`EditorObjectType` は当たり判定や挙動、`SpriteId` は描画する画像を表します。

同じ床ギミックでも、画像だけを変えて金属床や土管などとして使用できます。回転・反転も見た目の設定として保存するため、画像の回転が当たり判定を意図せず変更しないようにしています。

主なコード：[SpriteDatabase.h](2Dgame_1/Texture/SpriteDatabase.h) / [StageEditor.h](2Dgame_1/Editor/StageEditor.h)

### 6. 当たり判定と敵の管理

プレイヤーの衝突解決をX軸・Y軸に分け、前フレームの位置などを使って、床への着地と側面への接触を判別しています。高速で転がる鉄球のすり抜け対策には swept 判定を導入しました。

敵は `Enemy` を基底クラスとし、種類ごとの更新処理を派生クラスへ分けています。生成は `CreateEnemy()`、所有権は `std::unique_ptr`、複数の敵の管理は `std::vector` を使用しています。

| 敵タイプ | 内容 |
| --- | --- |
| WalkerEnemy | 地上を左右に巡回 |
| FlyerEnemy | 空中を上下に巡回 |
| JumpCopyEnemy | プレイヤーのジャンプ入力を模倣 |
| ShooterEnemy | クラス定義済み、射撃AIは未実装 |

主なコード：[StageCollision.cpp](2Dgame_1/Player/StageCollision.cpp) / [Enemy.h](2Dgame_1/Enemy/Enemy.h) / [EnemyManager.h](2Dgame_1/Enemy/EnemyManager.h)

### 7. ギミック同士の連動

ドラッグできるパーツとスナップ位置を使ったパズル、初期位置からの距離に応じて発動する仕組みを実装しています。

距離トリガーの状態を信号IDに変換し、同じ信号を参照するトゲの無効化やテクスチャ変更などに利用します。ステージごとにコードで連動関係を固定するのではなく、エディタ側から設定できる形にしています。

主なコード：[StageSnapPuzzle.cpp](2Dgame_1/Other/StageSnapPuzzle.cpp) / [StageGimmickSignal.cpp](2Dgame_1/Other/StageGimmickSignal.cpp) / [StageEventChanger.cpp](2Dgame_1/Other/StageEventChanger.cpp)

## 主なギミック

| 分類 | 例 |
| --- | --- |
| 地形・ブロック | 崩壊ブロック、透明ブロック、氷床、重力反転 |
| 移動・物理 | 円軌道床、横移動床、落下床、上下往復床、磁石、砲台、ばね |
| トラップ | 動くトゲ、追尾トゲ、回転鉄球、転がる鉄球、クレーン |
| パズル・イベント | ドラッグピース、スナップスロット、距離トリガー、信号連動 |
| 進行・演出 | 出口ドア、ワープホール、中間地点、コメントブロック、おじさんパンチ |
| アイテム | ジャンプ力・移動速度の上昇、無敵、過剰ジャンプ、デバフ |

## 遊び方

[Releases](https://github.com/tahayuu/2Dgame_1_new/releases) から遊ぶ用ZIPをダウンロードし、展開したフォルダ内のexeを起動してください。ZIP内から直接起動すると素材を読み込めない場合があります。

配布版v1.7は2026年10月公開のビルドです。mainにはその後のリファクタリングも含まれており、配布版と最新ソースは必ずしも同一ではありません。

| 操作 | 内容 |
| --- | --- |
| Space（タイトル） | ステージ選択 |
| ↑ / ↓、Enter | ステージ選択・決定 |
| ← / → または A / D | 左右移動 |
| Space / W / ↑ | ジャンプ（エレベーター上はSpace） |
| R | ばねを拾う・置く |
| Tab | ポーズ |
| W / ↑（出口付近） | ステージ移動 |
| Enter / Space（死亡画面） | リトライ |
| V / F1 | エディタ切り替え |

### エディタの操作（mainの仕様）

| 操作 | 内容 |
| --- | --- |
| 左クリック / 右クリック | 配置 / 削除 |
| 中クリックドラッグ / ホイール | カメラ移動 / ズーム（ツールバー上は種類変更） |
| T / Delete | 選択・設定パネル / 選択対象の削除 |
| 1〜9 / Tab | 種類の切り替え |
| Q / E、W / S | 新規配置サイズの調整 |
| R | グリッドサイズ切り替え |
| Ctrl+Z | 削除の取り消し |
| Ctrl+S / Ctrl+L | 保存 / CSV読み込み |
| V / F1 | 現在の編集内容を反映してプレイへ戻る |
| C / P | コピー / 貼り付け |
| [ / ] | スプライト切り替え |
| H / J | 左右反転 / 上下反転 |
| K / L | 90度回転 |
| - / = | 選択中の配置物のサイズ変更 |
| F2 または「使い方」ボタン | 操作説明の表示 |

## 開発環境とビルド

1. リポジトリをクローンする。

   ```bash
   git clone https://github.com/tahayuu/2Dgame_1_new.git
   ```

2. Visual Studio 2026（C++デスクトップ開発、MSVC v145、Windows SDK）を用意する。
3. ルートの `2Dgame_1.slnx` を開く。
4. raylibのヘッダ・ライブラリを利用できるように設定する。必要に応じてNuGetパッケージを復元する。
5. x64 / Debugでビルド・実行する。

プロジェクトにはWindows SDK 10.0.26100.0への環境依存のパス指定があるため、別のPCではSDKやライブラリの設定を調整する場合があります。実行時には `assets/`、`data/stages/`、`ojisan_lines.text` を参照できる配置にしてください。

### ステージデータ

通常ステージは `2Dgame_1/data/stages/stage_edit_*.csv`、エディタ用は `stage_editor_output.csv` を使用します。

```text
type,typeId,x,y,w,h,p0,p1,p2,p3,p4,p5,text,spriteId,rotation,flipX,flipY
```

敵の配置はCSV内の `[ENEMIES]` セクションに保存します。古いCSVにスプライト列がない場合にも対応しています。JSONは出力のみ実装しており、読み込みにはCSVを使用します。

## ディレクトリ構成

```text
2Dgame_1_new/
├─ README.md
├─ 2Dgame_1.slnx
└─ 2Dgame_1/
   ├─ main.cpp       # 初期化・ゲームループ・状態遷移
   ├─ GimmickFactory.h / .cpp # 生成
   ├─ GimmickAdapter.h / .cpp # 逆変換
   ├─ GimmickRoundTripTests.h # 往復変換テスト
   ├─ Player/        # 入力・プレイヤー・衝突解決
   ├─ Stage/         # ステージ・ギミック管理・更新・描画
   ├─ StageInit/     # 固定ステージ初期化
   ├─ Editor/        # ステージ編集・保存・読込・変換
   ├─ Enemy/         # 敵のクラスと管理
   ├─ Item/          # アイテム・効果管理
   ├─ Ojisan/        # セリフ・キャラクター演出
   ├─ Texture/       # スプライト管理
   ├─ Other/         # 音声・カメラ・UI・連動ギミック
   ├─ Docs/          # 開発メモ
   ├─ tests/         # 単体テスト
   ├─ assets/        # 画像・音声・フォント
   └─ data/stages/   # ステージ配置データ
```

## テストと今後の課題

[GimmickGroupの単体テスト](2Dgame_1/tests/test_gimmick_group.cpp) では、追加、容量超過、初期状態の保存・復元、範囲外アクセス、const参照、文字列を含むデータの復元を検証するコードを用意しています。

Visual Studio Developer PowerShellから、リポジトリのルートで次のようにテスト単体をビルドできます（assertを有効にして実行）。

```powershell
cl /nologo /EHsc /std:c++20 /utf-8 /I2Dgame_1 2Dgame_1/tests/test_gimmick_group.cpp /Fe:test_gimmick_group.exe
.\test_gimmick_group.exe
```

### 往復変換テスト

[GimmickRoundTripTests.h](2Dgame_1/GimmickRoundTripTests.h) に57種類の正規化後の往復変換テストと登録件数の検証を実装しています。Visual Studioのデバッグ用コマンド引数に `--test-gimmicks` を指定して実行します。成功時の出力は `Round trip failures: 0` です。通常起動時は引数を外してください。

2026年12月19日：開発者によるビルド・ゲーム動作確認は完了。自動テストの実行結果は未記録です。

現在取り組んでいること・今後改善したいこと：

- 未移行ギミックの管理方法を整理する
- StageEditorIOの反復処理の共通化、Factory内部の整理、逆変換の範囲チェック
- CommentBlockの辞書参照キーの保持と変換テストの境界値拡充
- CSVの不正入力・容量超過・旧形式との互換性に対するテストを増やす
- 衝突判定やギミック連動の回帰テスト、自動ビルドを整備する
- フレーム時間などを計測し、設計変更の効果を確認する

ステージ4はCSVで配置データを管理しており、固定配置の `StageInit_4.cpp` は空の状態です。Texture Paint、JSON読み込み、Shooterの射撃AIなどは未完成です。

## 開発履歴・資料

- [コミット履歴](https://github.com/tahayuu/2Dgame_1_new/commits/main/)
- [技術メモ：データ駆動型設計・ギミック管理など](2Dgame_1/Docs/memo.txt)
- [エディタ開発メモ](2Dgame_1/Docs/memo_Editor.txt)
- [旧README（過去の仕様を含む）](README.txt)

開発では生成AIも、コメント作成やコード整理などの支援に利用しています。

## ライセンス

ソースコードのライセンスは [LICENSE](2Dgame_1/LICENSE) を参照してください。画像・音声・フォントなどの素材については、それぞれの利用条件を確認してください。
