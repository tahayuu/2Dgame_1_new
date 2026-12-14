# -*- coding: utf-8 -*-
"""元の作者・日時を復元し、現在の日本語メッセージを維持する。"""
import argparse
import os
import subprocess
import sys

REPO = 'tahayuu/2Dgame_1_new'
ORIGINAL = '040a62460632773a3bb60080c91e55de2b185cc8'
CURRENT = '71a2a82f2561700f3038ab9ed19c5b2163c2aaac'
BASE = 'a6a696c9501c701906a224b4c2129ac09e1f0e5a'
BACKUP = 'backup/commit-messages-20261214'
COUNT = 16


def git(*args, data=None):
    p = subprocess.run(['git', *args], input=data, stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE)
    if p.returncode:
        raise RuntimeError('git ' + ' '.join(args) + '\n' + p.stderr.decode('utf-8', 'replace'))
    return p.stdout


def out(*args):
    return git(*args).decode('utf-8').strip()


def require(condition, message):
    if not condition:
        raise RuntimeError(message)


def remote_head(branch):
    result = out('ls-remote', '--heads', 'origin', 'refs/heads/' + branch)
    return result.split()[0] if result else None


def read_commit(sha):
    raw = git('cat-file', 'commit', sha)
    header, sep, message = raw.partition(b'\n\n')
    require(bool(sep), 'Invalid commit: ' + sha)
    lines = header.split(b'\n')
    # Only the known unsigned, single-parent commit format is accepted.
    require([line.split(b' ', 1)[0] for line in lines] ==
            [b'tree', b'parent', b'author', b'committer'],
            'Unexpected commit headers: ' + sha)
    return lines, message


def build_restored(original, current, base, count, apply=False):
    old = out('rev-list', '--reverse', base + '..' + original).splitlines()
    new = out('rev-list', '--reverse', base + '..' + current).splitlines()
    require(len(old) == len(new) == count, 'Unexpected history length')
    old_parent = new_parent = restored_parent = base
    for a, b in zip(old, new):
        ah, _ = read_commit(a)
        bh, bm = read_commit(b)
        require(ah[1] == b'parent ' + old_parent.encode('ascii') and
                bh[1] == b'parent ' + new_parent.encode('ascii'), 'Nonlinear or changed history')
        require(ah[0] == bh[0], 'Tree mismatch: ' + a)
        # Preserve the original raw author and committer lines, including timezone.
        # Only parent and message are replaced.
        target = [ah[0], b'parent ' + restored_parent.encode('ascii'), ah[2], ah[3]]
        raw = b'\n'.join(target) + b'\n\n' + bm
        cmd = ['hash-object', '-t', 'commit']
        if apply:
            cmd += ['-w']
        sha = git(*cmd, '--stdin', data=raw).decode('ascii').strip()
        if apply:
            rh, rm = read_commit(sha)
            require(rh == target and rm == bm, 'Verification failed: ' + sha)
        date = out('show', '-s', '--format=%aI', a)
        print(f'{a[:8]} -> {sha[:8]}  {date}  {bm.splitlines()[0].decode("utf-8")}')
        old_parent, new_parent, restored_parent = a, b, sha
    require(old_parent == original and new_parent == current, 'Unexpected tip')
    return restored_parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--apply', action='store_true', help='GitHub mainに反映')
    args = parser.parse_args()
    origin = out('remote', 'get-url', 'origin').rstrip('/')
    valid = {'https://github.com/' + REPO, 'git@github.com:' + REPO,
             'ssh://git@github.com/' + REPO}
    require(origin.removesuffix('.git') in valid, '対象のGitHubリポジトリではありません。')
    require(remote_head('main') == CURRENT, 'mainが変更されています。上書きせず中止します。')
    require(remote_head(BACKUP) == ORIGINAL, '元のバックアップが確認できません。')
    # Explicitly fetch both remote tips without checking out or resetting any local branch.
    git('fetch', '--no-tags', 'origin', 'refs/heads/main', 'refs/heads/' + BACKUP)
    tip = build_restored(ORIGINAL, CURRENT, BASE, COUNT, args.apply)
    print('\n復元予定のHEAD:', tip)
    if not args.apply:
        print('確認のみ。--apply を付けて実行するとGitHub mainへ反映します。')
        return
    require(out('rev-parse', tip + '^{tree}') == out('rev-parse', CURRENT + '^{tree}'), 'Final tree mismatch')
    require(remote_head(BACKUP) == ORIGINAL, 'バックアップが変化しました。')
    # The server rejects the push if anyone has updated main since the previous check.
    git('push', '--force-with-lease=refs/heads/main:' + CURRENT,
        'origin', tip + ':refs/heads/main')
    require(remote_head('main') == tip, '反映後の確認に失敗。GitHubを確認してください。')
    print('GitHub mainへの復元を確認しました。ローカルの作業ファイル・ブランチは変更していません。')


if __name__ == '__main__':
    try:
        main()
    except (RuntimeError, OSError) as e:
        print(str(e), file=sys.stderr)
        sys.exit(1)
