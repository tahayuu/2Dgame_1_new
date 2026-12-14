# -*- coding: utf-8 -*-
"""GitHub mainの旧98件の説明文を変更する。既存のマージ構造と日時を保持する。"""
import argparse
import os
import subprocess
import sys

REPO = "tahayuu/2Dgame_1_new"
EXPECTED = "5a59937a9e0ae4dad79cd222e8ce033f291bb41d"
BACKUP = "backup/before-reword-98-20261214"
EXPECTED_COUNT = 131
MESSAGES = {'a6a696c9': 'ギミックの定義を種類ごとに整理\n\nGimmickGroupに移行したギミックの定義をStageTypes.h内でまとめ、見つけやすくした。', '7cddabc4': 'mainブランチの変更を取り込む\n\nGitHub側のmainとローカルの変更をマージした。', '2fc0ee36': '吹っ飛ばし壁などの定義を整理\n\nStageTypes.hの移動床や吹っ飛ばし壁、ジャンプ台に関する定義の位置を整理した。', '32e6d45f': 'GimmickGroupの定義とリセット処理の整理を反映（PR #3）\n\nギミックの宣言位置と初期化・リセット処理をまとめたブランチをmainに取り込んだ。', '8ea07b89': 'Stageの初期化とリセット処理の記述を整理\n\nGimmickGroupに移行した処理と未移行の処理を区別しやすいように、Stage.cppの記述を整理した。', '7ef61376': 'StageTypesのギミック宣言を整理\n\n移行済みギミックの宣言をまとめ、ジャンプ台や吹っ飛ばし壁のプレイヤー状態に関するコメントを変更した。', 'c8b118f6': 'GimmickGroupの定義と管理処理をまとめる\n\n移行したギミックの定義やリセット、クリア処理をまとめて管理しやすくした。', '687da7a9': '移動床と危険物10種類のGimmickGroup移行を反映（PR #2）\n\n移動するトゲや鉄球、床をGimmickGroupに移行したブランチをmainに取り込んだ。', 'b66428f5': 'ステージ3の未使用トゲに関するコメントを修正\n\n旧コードでは配置数が0で動作していなかったトゲを、移行後も有効にしないことが分かるようにした。', 'bd68b7ff': 'ステージ2の横移動床の初期化を修正\n\nまだGimmickGroupへ移行していない横移動床の初期化に、トゲの個数ではなく専用のカウンタを使うようにした。', 'ec1a7ea5': 'ステージ1の横移動床の初期化を修正\n\n横移動床の初期化ループでmovePlatformCountXを参照するように変更した。', 'cf9cb58e': 'エディタの配置数設定の記述を整理\n\nStageEditorIO.cppの横移動床とスイッチ連動床の配置数を設定する部分のインデントを整理した。', 'f2de3c6c': '移動床のリセット処理の記述を整理\n\nStage.cpp内の落下床や上昇床、上下移動床のReset呼び出しの記述を揃えた。', '85631605': 'ステージ2の不要になった初期状態コピーを削除\n\nGimmickGroupへの移行で不要になったトゲなどの初期状態コピー処理を取り除いた。', '4615b16d': 'ステージ1の不要になった初期状態コピーを削除\n\nGimmickGroupで初期状態を保持するようになったギミックのコピー処理を取り除いた。', '21dcd27f': '移動するトゲや床をGimmickGroupへ移行\n\n移動系の危険物や床の配置数、実行中の状態、初期状態をGimmickGroupで管理するようにした。', '83f00a08': 'ギミック4種類のGimmickGroup移行を反映（PR #1）\n\n未移行だったギミック4種類の管理方法を変更したブランチをmainに取り込んだ。', '9ce033d8': 'デバッグステージの仮配置を修正\n\n吹っ飛ばし壁とジャンプ台の仮配置を、従来の個数設定からGimmickGroupのAddに変更した。', '2eafc1c9': 'ステージ2の移行後のコードを整理\n\nStageInit_2.cppのリファクタリングに関連する記述を整えた。', 'aba71c6e': 'エディタのジャンプ台生成処理の記述を整理\n\nGimmickGroupへの移行後に、ジャンプ台のパラメータを設定する部分のインデントを揃えた。', '9620ec45': 'ギミック4種類をGimmickGroupへ移行\n\nギミックごとに持っていた配列と配置数の管理をGimmickGroupにまとめた。', '367eac97': 'mainブランチの変更を取り込む\n\nGitHub側のmainとローカルの変更をマージした。', '05fea9a8': '氷床と速度低下床をGimmickGroupへ移行\n\n氷床とMoveDownPlatformの管理方法を変更し、当たり判定や描画、エディタ側の参照も修正した。ステージデータも更新した。', 'a69d0442': '配布版のエディタ機能を開放\n\nリリース版でもステージエディタを触れるよう、一時的に利用制限を解除した。', '38aa7137': 'エディタの説明文とステージデータを修正\n\n操作説明の文字列を変更し、各ステージの出口やリスポーン地点などの配置データを更新した。', 'aa9e1901': 'エディタからVキーでゲームへ反映\n\nCtrl+Sは保存用として残し、Vキーでエディタの変更をゲームへ反映するようにした。', 'f8217f28': 'mainブランチの変更を取り込む\n\nGitHub側のmainとローカルの変更をマージした。', 'b4730356': '過剰ジャンプ薬の保存バグを修正\n\nexcessJumpPotionがCSVに正しく保存されていなかった問題を修正した。', '0d5cb3b4': 'ステージ2の過剰ジャンプ薬とCSVの型情報を修正\n\n通常のジャンプ薬になっていたステージ2のアイテム効果を修正し、CSV保存時にアイテムの種類を保持するようにした。', 'ad84137e': 'READMEの遊び方と開発方法を更新\n\n配布版と開発版でのエディタの利用方法をREADMEに追記した。', 'a3cdfe50': '敵のデータをカプセル化\n\nEnemy.hで公開していたフィールドを整理し、外部からの参照や変更をアクセサ経由にする作業を進めた。', '9eb193ce': '敵の管理に純粋仮想関数を導入\n\n敵の共通処理を親クラスにまとめ、種類ごとの処理を派生クラスで管理するようにした。', '18c60592': '移行済みギミックのリセット処理をまとめる\n\nGimmickGroupに移行済みのギミックについて、Stage内のReset呼び出しをまとめた。', '0e25381b': 'mainブランチの変更を取り込む\n\nGitHub側のmainとローカルの変更をマージした。', '4c5d8fa0': 'ギミック13種類のGimmickGroup移行を進める\n\nギミックごとの管理処理をGimmickGroupへ移す作業を13種類まで進めた。', '4de7a88d': 'データ駆動型設計についての開発メモを更新\n\nしばらく更新していなかったメモに、ステージデータの管理方法やリファクタリングについて追記した。', '7162339b': 'ソースファイルのフォルダ構成を整理\n\nVisual Studio上だけで行っていたフォルダ分けを、GitHub上の実際のファイル配置にも反映した。', 'bc31bf34': 'ギミックの管理処理をテンプレートで共通化\n\nStageTypes.hに個別に持っていたギミックのデータをGimmickGroupにまとめ、管理しやすくする作業を始めた。', 'b64c12df': 'ギミックの効果音を追加\n\n主にステージ内のオブジェクトに関する効果音を追加した。', 'd14fae64': '吹っ飛ばし壁の判定が残るバグを修正\n\nノックバック壁の判定が残り続けていた問題を修正した。', 'c1036c10': 'ステージ配置と初期位置を調整\n\nステージデータのリスポーン地点などを変更し、プレイヤーのデフォルト開始位置と不要な付随ファイルを整理した。', 'ed089437': 'リリース用の設定とステージ配置を調整\n\nVisual Studioのビルド設定とウィンドウタイトルを変更し、ステージ3・4のリスポーン地点を調整した。', '564bd1ec': 'カーソル床の挙動修正と中間地点の追加\n\nプレイヤーがカーソル床に乗っている間は床を動かさないようにし、中間地点を実装した。', 'ce9112eb': 'ステージ2のリスポーン地点と開始位置を変更\n\nステージ2のリスポーン地点を追加し、main.cppのデフォルト開始位置を調整した。', '3e2f74c2': '画像素材とステージ1のBGMを追加\n\n画像やスプライトの登録内容を更新し、ステージ1のBGMや会話関連の処理も変更した。', '1c374243': '不要な素材管理ファイルを削除\n\nassetsと配布用フォルダに含まれていたdesktop.iniなどの付随ファイルを削除した。', 'e06153c2': 'ステージ1〜4のストーリーを追加\n\nステージ1から4までのストーリーに関するデータを追加した。', 'bdec6af7': 'ステージ1クリア後の会話を追加\n\nステージ1をクリアした後に、おじさんとの会話が入るようにした。', 'd1145f7a': '距離に応じて別のギミックを動かす仕組みを実装\n\nピースを初期位置から離すと信号を出すDistanceTriggerPieceを追加した。信号によるトゲの無効化や画像変更、自動復帰の設定に対応し、エディタでの配置とCSV保存・読み込みも実装した。', 'f31ab8ea': 'ピースを組み合わせるパズルを追加\n\nピースのスワップを利用した新しいパズルギミックを追加した。', '32169692': 'mainブランチの変更を取り込む\n\nGitHub側のmainとローカルの変更をマージした。', 'ab20cf87': 'READMEの技術説明と素材ファイルを整理\n\nREADMEに開発開始日や使用技術、ゲームの特徴を追記し、素材と配布用フォルダの付随ファイルを整理した。', '2ee516fe': 'mainブランチの変更を取り込む\n\nGitHub側のmainとローカルの変更をマージした。', 'ce0a3958': '条件に応じて画像を変更するギミックを追加\n\nプレイヤーが指定した場所に到達すると、対象のテクスチャを変更するイベントオブジェクトを実装した。', '3c7a7855': 'READMEに開発状況と追加機能を追記\n\n現在のゲームに実装した機能や開発状況をREADMEに追加した。', 'c53d1ffa': 'Y→X→Yの順に移動する床を追加\n\n縦方向、横方向、縦方向の順に移動する床を実装した。', 'ed14228e': 'ステージ3のカメラ追従を調整\n\nプレイヤーが指定のY座標を越えた場合に上方向へ追従するよう、ステージ3のカメラ設定を変更した。', 'b503296b': 'ステージ4の制作とギミックの調整\n\nステージ4の前半を制作し、スイッチ連動床の縦移動に対応した。磁石と横方向のトゲのバグを修正し、ステージ用の画像やBGMも追加した。', '8ecdccdd': '崩壊ブロックの復元と横トゲの検知範囲を修正\n\n死亡後にBottomBreakBlockが復元されない問題を修正した。横方向に動くトゲを左右から検知できるようにし、距離の許容値を追加した。', '05a0c404': 'タイトル画面などのUIを改善\n\nタイトル画面のUIを調整し、関連するバグを修正した。', 'c9dc16e5': 'mainブランチの変更を取り込む\n\nGitHub側のmainとローカルの変更をマージした。', '39e65540': 'テクスチャとタイトル画面の文字位置を調整\n\nテクスチャを反映し、タイトル画面に表示する文字の位置を変更した。', 'f7fd5eea': 'READMEの見出しと画像フォルダの説明を修正\n\n追加機能の見出しを変更し、画像の保存場所に関する説明を更新した。', '0cf14a68': 'スイッチの画像追加と横方向の衝突判定を修正\n\n一時床を出すスイッチの画像を反映した。プレイヤーがブロックに食い込んだ際に端まで瞬間移動する問題を修正した。', '4f451147': '各ファイルと関数の説明を追加\n\n以前に作った処理を見返す際に目的を思い出すのに時間がかかったため、ファイルの役割や関数、変数の意味、注意点をコメントに追記した。説明の作成にはGPT-5.3-Codexを利用した。', '378d876f': 'プレイヤーの死亡アニメーションを追加\n\n死亡時に23フレームのアニメーションを再生するようにした。', '3b92d31b': '装飾オブジェクトとコメント表示、画像描画を改善\n\n当たり判定のない装飾を追加し、看板や木などを配置できるようにした。コメントの文字化けと、移動するギミックの画像差し替え処理も修正した。', 'b24b68ab': '遊ぶためのZIPファイルを公開\n\nGitHub Releasesからゲームをダウンロードして遊べるようにした。', 'ffaaa395': 'エディタにコピー・サイズ変更・回転機能を追加\n\nTキーで選択したオブジェクトのコピーや大きさ変更、回転ができるようにした。', 'e2c89d32': 'ギミックの挙動と見た目を分けて管理\n\n同じギミックでも異なるステージの見た目に使えるよう、SpriteIdで画像を差し替える仕組みを作成した。エディタでの画像変更や回転・反転、保存と読み込みにも対応した。', 'db28e819': '敵の状態に応じたテクスチャを追加\n\nプレイヤーとの接触や敵を倒したときの画像を反映した。', 'e38524d6': '敵の通常テクスチャを追加\n\n敵に画像を設定した。アニメーションを使う方式から、静止画像を表示する方式へ変更した。', '866c0ca5': 'main.cppの処理を別ファイルへ移す\n\nmainに集中していた処理を別ファイルで管理し、読み返しや修正をしやすくした。', 'cb72a8f4': 'BGMとメニュー操作の効果音を追加\n\nタイトルとステージ1・2のBGMを追加した。ポーズやステージ選択、決定時の効果音も実装した。', '6eb9c4fa': 'スイッチ連動床とプレイヤーの衝突判定を改善\n\n前フレームの位置と横方向の重なりを使って着地を判定するようにした。角での誤判定やばね移動時の横方向への瞬間移動も修正した。', '2b64f421': 'カーソルで操作する一時床スイッチを追加\n\nカーソルで操作すると床が出現するギミックを実装した。床が消えるまでの時間をエディタで設定できるようにした。', '96b5fdd2': '高速で転がる鉄球のすり抜け判定を改善\n\n移動速度が高いと物体を通り抜けることがあったため、swept判定を導入した。', '244b3148': '鉄球の転がる方向をエディタで変更可能にする\n\ndirに-1または1を設定することで左右の移動方向を変えられるようにした。', '0f6d9cb9': '実行に必要なファイルを配布用フォルダにまとめる\n\nexeとraylibなどの実行に必要なファイルを同じ配布フォルダにまとめ、ZIPにした。', '661906cb': 'ステージデータと素材をGitの管理対象にする\n\n実行時に使用する素材とCSVをx64/Debugからassetsとdata/stagesへ移し、Gitで管理できるようにした。', 'ae9b436f': 'ステージCSVの相対パスを修正\n\n実行ファイルの場所が基準になって古いCSVを優先して読み込んでいたため、ステージデータの参照方法を修正した。', '99dba7cc': 'プレイヤーのジャンプを真似する敵を追加\n\nプレイヤーがジャンプすると一緒にジャンプする敵を実装した。', '9528a5e2': 'エディタでの敵の配置と保存に対応\n\n敵の種類ごとの配置、選択、削除とパラメータ編集を追加した。CSV保存・読み込みやEnemyManagerへの反映にも対応した。', '03cbfb72': '新しい敵とエディタの敵配置機能の制作を進める\n\nプレイヤーのジャンプを真似する敵の制作と、エディタで敵を配置する仕組みの拡張を進めた。', 'e88e5ebd': 'エディタのパラメータ定義にコメントを追加\n\nParamDefとTypeParamInfoが何を管理する構造体なのか分かるよう、コメントを追記した。', '058bdbed': '出口ドアとワープホールの実装、砲台のバグ修正\n\nステージの出口ドアとワープホールを実装した。砲台の速度維持とスイッチ連動床のバグも修正した。', '67e601ef': 'ゲーム本体のソースをリポジトリへ追加\n\n別リポジトリへの参照だった2Dgame_1を実ファイルとして管理する構成に変更し、プロジェクト設定やゲームのソースを追加した。', '34524f45': '2Dgame_1の参照コミットを更新\n\nゲームプロジェクトへの参照先を新しいコミットへ変更した。', '2650537e': 'READMEにゲーム概要と操作方法を記載\n\n作品名、使用技術、ゲームとエディタの概要、操作方法をREADMEにまとめた。', '89c2672d': 'READMEを作成\n\nゲームの説明を記載するためのREADME.txtを追加した。', 'dc1a834c': 'ゲームプロジェクトの参照とソース配置を更新\n\n2Dgame_1の参照コミットを更新し、Stage関連などのソースファイル構成を変更した。', '1d186466': 'Visual Studioのプロジェクト設定を追加\n\n2Dgame_1.vcxprojを追加し、ビルド構成をリポジトリで管理するようにした。', '78c40cd9': '沼地のピクセルアート素材ファイルを変更\n\nfree-swamp-game-tileset-pixel-art.zipに関するファイル構成を更新した。', 'e50ea2c5': '2Dgame_1プロジェクトを追加\n\nゲームプロジェクトをリポジトリへ追加した。', '90089a64': 'Gitの除外設定を更新\n\n.gitignoreのx64フォルダやビルド生成物に関する設定を変更した。', '08e56ff8': 'main.cppのStage生成に関する記述を整理\n\nStageのポインタと参照の生成に関する古い記述を削除した。', '9c23492d': 'ゲームのソースと素材、開発設定を登録\n\nソリューション、ゲーム関連のソースや素材、Copilotの開発指示ファイルなどを追加した。', '5ad5f806': 'Visual Studioの生成ファイルをGit管理から除外\n\n.gitignoreを作成し、.vsやDebug、Release、x64などのビルド・作業用ファイルを除外する設定を追加した。'}


def git(*args, data=None):
    command = ['git', '-c', 'gc.auto=0', '-c', 'maintenance.auto=false',
               '-c', 'fetch.writeCommitGraph=false', *args]
    env = dict(os.environ, GIT_NO_REPLACE_OBJECTS='1')
    p = subprocess.run(command, input=data, stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE, env=env)
    if p.returncode:
        raise RuntimeError('git ' + ' '.join(args) + '\n' + p.stderr.decode('utf-8', 'replace'))
    return p.stdout


def out(*args):
    return git(*args).decode('utf-8').strip()


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def remote_head(branch):
    result = out('ls-remote', '--heads', 'origin', 'refs/heads/' + branch)
    return result.split()[0] if result else None


def parse_raw(raw):
    head, sep, message = raw.partition(b'\n\n')
    require(bool(sep), 'Invalid commit object')
    fields = []
    for line in head.split(b'\n'):
        if line.startswith(b' '):
            require(bool(fields), 'Invalid continuation')
            fields[-1] += b'\n' + line
        else:
            fields.append(line)
    return fields, message


def key(field):
    return field.split(b' ', 1)[0]


def read_commit(sha):
    return parse_raw(git('cat-file', 'commit', sha))


def rewrite(head, messages, expected_count, write=False):
    order = out('rev-list', '--topo-order', '--reverse', head).splitlines()
    require(len(order) == expected_count, f'Unexpected history count: {len(order)}')
    resolved = {}
    for short, message in messages.items():
        matches = [sha for sha in order if sha.startswith(short)]
        require(len(matches) == 1, 'Missing or ambiguous commit: ' + short)
        resolved[matches[0]] = message.encode('utf-8') + b'\n'
    require(len(resolved) == len(messages), 'Duplicate target')
    mapping = {}
    signatures = []
    merges = 0
    for old in order:
        fields, old_message = read_commit(old)
        parents = [f[7:].decode('ascii') for f in fields if key(f) == b'parent']
        require(all(p in mapping for p in parents), 'Parent missing: ' + old)
        merges += len(parents) > 1
        changed = old in resolved or any(mapping[p] != p for p in parents)
        message = resolved.get(old, old_message)
        if not changed:
            mapping[old] = old
            continue
        require(not any(key(f) == b'mergetag' for f in fields), 'mergetag detected; cannot safely rewrite ' + old)
        if old in resolved:
            require(all(f.split(b' ',1)[1].lower() in (b'utf-8', b'utf8') for f in fields if key(f) == b'encoding'), 'Non-UTF8 message encoding: ' + old)
        new_fields = []
        for f in fields:
            k = key(f)
            if k in (b'gpgsig', b'gpgsig-sha256'):
                if old not in signatures:
                    signatures.append(old)
                continue
            if k == b'parent':
                f = b'parent ' + mapping[f[7:].decode('ascii')].encode('ascii')
            new_fields.append(f)
        raw = b'\n'.join(new_fields) + b'\n\n' + message
        sha = git('hash-object', '-t', 'commit', *(['-w'] if write else []), '--stdin', data=raw).decode('ascii').strip()
        mapping[old] = sha
        if write:
            actual, actual_message = read_commit(sha)
            require(actual == new_fields and actual_message == message, 'Object verification failed: ' + old)
            for k in (b'tree', b'author', b'committer'):
                require([f for f in fields if key(f)==k] == [f for f in actual if key(f)==k], 'Metadata mismatch: '+old)
            require([f[7:].decode('ascii') for f in actual if key(f)==b'parent'] == [mapping[p] for p in parents], 'Parent mismatch: '+old)
        if old in resolved:
            print(f'{old[:8]} -> {sha[:8]}  {message.splitlines()[0].decode("utf-8")}')
    require(len(set(mapping.values())) == len(order), 'Commit collision: history topology would change')
    return mapping[head], signatures, merges


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--apply', action='store_true', help='GitHub mainを更新')
    parser.add_argument('--allow-signature-loss', action='store_true', help='再生成に伴う署名の消失を許可')
    args = parser.parse_args()
    origin = out('remote', 'get-url', 'origin').rstrip('/').removesuffix('.git')
    require(origin in {'https://github.com/'+REPO, 'git@github.com:'+REPO, 'ssh://git@github.com/'+REPO}, 'Wrong repository')
    require(remote_head('main') == EXPECTED, 'main has changed since review. Stop without overwriting.')
    git('fetch', '--no-tags', 'origin', 'refs/heads/main')
    require(remote_head('main') == EXPECTED, 'main changed during fetch')
    tip, signatures, merges = rewrite(EXPECTED, MESSAGES, EXPECTED_COUNT)
    print(f'\n対象: {len(MESSAGES)}件 / 全履歴: {EXPECTED_COUNT}件 / マージ: {merges}件')
    print('署名が失われるコミット:', ', '.join(s[:8] for s in signatures) or 'なし')
    print('変更予定のHEAD:', tip)
    if not args.apply:
        print('確認のみ。mainや作業ファイルは変更していません。')
        return
    require(not signatures or args.allow_signature_loss, '署名消失の許可が必要です。--allow-signature-loss を指定する前に確認してください。')
    old_backup = remote_head(BACKUP)
    require(old_backup in (None, EXPECTED), 'Unexpected backup branch')
    if old_backup is None:
        git('push', '--force-with-lease=refs/heads/'+BACKUP+':', 'origin', EXPECTED+':refs/heads/'+BACKUP)
    require(remote_head(BACKUP)==EXPECTED, 'Backup verification failed')
    new_tip, sig2, merge2 = rewrite(EXPECTED, MESSAGES, EXPECTED_COUNT, write=True)
    require((new_tip,sig2,merge2)==(tip,signatures,merges), 'Preview mismatch')
    require(out('rev-parse', new_tip+'^{tree}') == out('rev-parse', EXPECTED+'^{tree}'), 'Final tree mismatch')
    require(len(out('rev-list',new_tip).splitlines()) == EXPECTED_COUNT, 'Final commit count mismatch')
    git('push', '--force-with-lease=refs/heads/main:'+EXPECTED, 'origin', new_tip+':refs/heads/main')
    require(remote_head('main')==new_tip, 'Remote verification failed; check GitHub')
    print('GitHub mainへの反映を確認しました。ローカルのブランチや作業ファイルは変更していません。')


if __name__=='__main__':
    if hasattr(sys.stdout,'reconfigure'):
        sys.stdout.reconfigure(errors='replace')
    try:
        main()
    except (RuntimeError, OSError) as e:
        print(str(e), file=sys.stderr)
        sys.exit(1)
