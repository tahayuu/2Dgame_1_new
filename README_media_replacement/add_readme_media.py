from pathlib import Path
import re
import subprocess
import sys

root = Path(__file__).resolve().parent
readme = root / 'README.md'
media = root / 'docs' / 'media'
required = ['title.jpg', 'gameplay-event.jpg', 'gameplay.gif', 'gameplay.mp4', 'introduction.mp4', 'editor.gif']
if not readme.is_file() or any(not (media / name).is_file() for name in required):
    sys.exit('README.md or media files not found. Extract the ZIP into the repository root first.')
try:
    git_root = subprocess.check_output(['git','rev-parse','--show-toplevel'],cwd=root,text=True).strip()
except (OSError, subprocess.CalledProcessError):
    sys.exit('Git repository not found.')
if Path(git_root).resolve() != root:
    sys.exit('Run from the repository root.')
original = readme.read_bytes().decode('utf-8-sig')
newline = '\r\n' if '\r\n' in original else '\n'
text = original.replace('\r\n', '\n')
section = '''## 紹介映像・プレイ画面

<img src="docs/media/title.jpg" alt="イージーなんていわせないのタイトル画面" width="720">

**[ゲーム紹介映像（2分36秒・MP4）](docs/media/introduction.mp4)** ｜ [プレイ映像（約12秒・MP4）](docs/media/gameplay.mp4)

### ゲームプレイ

通常の足場に見える場所にも罠が仕掛けられており、失敗を通して攻略方法を考えていくゲームです。

<img src="docs/media/gameplay.gif" alt="森林ステージのアクションと死亡演出" width="720">

### ステージエディタ

ゲーム内でギミックを配置し、編集した内容をすぐにプレイして確認できます。

<img src="docs/media/editor.gif" alt="ステージ編集からテストプレイへの切り替え" width="720">

### おじさんの演出

プレイ中のイベントや死亡時のリアクションを通して、失敗も楽しめるようにしています。

<img src="docs/media/gameplay-event.jpg" alt="工場ステージでのおじさんの演出" width="720">

'''
if '## 紹介映像・プレイ画面\n' in text and 'docs/media/editor.gif' in text:
    print('README media section is already present. No changes made.')
    sys.exit(0)
pattern = r'(?ms)^## スクリーンショット\n.*?(?=^## ゲームの特徴\s*$)'
updated, n = re.subn(pattern, lambda _: section, text)
if n == 0:
    # The old screenshot section may already have been removed from main.
    heading = '## ゲームの特徴\n'
    if text.count(heading) != 1 or '## スクリーンショット' in text or '## 紹介映像・プレイ画面' in text:
        sys.exit('Expected README headings not found. No changes made.')
    updated = text.replace(heading, section + heading, 1)
    n = 1
if n != 1:
    sys.exit('Expected README section not found exactly once. No changes made.')
if 'screenshot000.png' in updated or 'screenshot001.png' in updated:
    sys.exit('Old screenshot references remain. No changes made.')
readme.write_bytes(updated.replace('\n', newline).encode('utf-8'))
print('README.md updated. No Git commits or pushes were performed.')
print('Review git diff -- README.md before committing.')
