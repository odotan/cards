# pushboth.sh: one commit with the web app and the puck. $1: the version; the message is in /tmp/msg
cd /home/claude/cards && git pull --rebase -q; tar cf - --exclude=__pycache__ --exclude='puck-v*-*.bin*' --exclude=snapshot-1.2.23 --exclude='older-v*' --exclude=.task --exclude=.task-notes -C /mnt/project-files/puck-firmware . | (cd esp32 && tar xf - --no-same-owner); cp -r --preserve=mode,timestamps /mnt/project-files/phrase-to-seed/. .
find . -path ./.git -prune -o -type f -exec touch {} +
git checkout HEAD -- esp32/previews/v1.1.422-arc-to-the-edge.png 2>/dev/null
git add -A; git ls-files | grep -v '^esp32/' | grep -vx '.nojekyll\|RELEASE.sha256' | LC_ALL=C sort | tr '\n' '\0' | xargs -0 sha256sum > RELEASE.sha256; cp RELEASE.sha256 /mnt/project-files/phrase-to-seed/; git add -A; git status --short | cut -c1-120 | head -90
echo "--- looks like a secret:"; git diff --cached | grep -aiE "^\+.*(hotmail|ghp_|api[_-]?key|BEGIN .*PRIVATE)" | cut -c1-150 | head
