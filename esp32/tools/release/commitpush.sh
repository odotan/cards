# commitpush.sh V: commits what pushboth.sh staged, checks the commit itself, pushes, waits until the page is out
cd /home/claude/cards
grep -o "PAGE_VERSION = '[^']*'" index.html | grep -q "'v$1'" || { echo wrong version; exit 1; }
export GIT_AUTHOR_NAME=Ofir GIT_COMMITTER_NAME=Ofir GIT_AUTHOR_EMAIL=3214133+ODOTAN@users.noreply.github.com GIT_COMMITTER_EMAIL=3214133+ODOTAN@users.noreply.github.com
git commit -q -F /tmp/msg; T=$(mktemp -d); git archive HEAD | tar x -C $T
( cd $T && grep -q "PAGE_VERSION = 'v$1'" index.html && [ "$(grep -m1 '^## v' CHANGELOG.md | cut -d' ' -f2)" = "v$1" ] && [ "$(grep -m1 '^## v' esp32/CHANGELOG.md | cut -d' ' -f2)" = "v$1" ] && grep -q "\"$1\"" esp32/main/version.h && sha256sum -c RELEASE.sha256 --quiet && cd esp32/release && sha256sum -c puck-v$1.bin.sha256 ) || { echo "THE COMMIT IS WRONG, not pushed"; git reset -q --soft HEAD~1; exit 1; }; echo commit checked
git push -q origin HEAD:main; git fetch -q origin main; git log origin/main --format='%h %an %cn %s' -1; sleep 15
S=$(git rev-parse HEAD); for i in $(seq 1 9); do D=$(gh api "repos/ODOTAN/cards/deployments?per_page=1" --jq '.[0]|select(.sha=="'$S'")|.id'); [ -n "$D" ] && R=$(gh api "repos/ODOTAN/cards/deployments/$D/statuses" --jq '.[0].state') && echo "$R" && [ "$R" = success ] && break; sleep 9; done
gh api "repos/ODOTAN/cards/contents/esp32/release/puck-v$1.bin?ref=$S" -H 'Accept: application/vnd.github.raw' | sha256sum
