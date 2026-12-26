# pushweb.sh: the web app alone, with the puck folder as it was last released. $1: the version; the message is in /tmp/msg
cd /home/claude/cards && git pull --rebase -q; cp -r --preserve=mode,timestamps /mnt/project-files/phrase-to-seed/. .; for f in ${NOT:-}; do rm -f $f; done
find . -path ./.git -prune -o -path ./esp32 -prune -o -type f -exec touch {} +   # git once took a new index.html of the same size for the old one (1.1.437)
git add -A; git ls-files | grep -v '^esp32/' | grep -vx '.nojekyll\|RELEASE.sha256' | LC_ALL=C sort | tr '\n' '\0' | xargs -0 sha256sum > RELEASE.sha256; cp RELEASE.sha256 /mnt/project-files/phrase-to-seed/; git add -A; git status --short; git diff --cached | grep -aiE "^\+.*(hotmail|ghp_|BEGIN .*PRIVATE)" | cut -c1-150 | head
grep -o "PAGE_VERSION = '[^']*'" index.html | grep -q "'v$1'" || { echo wrong version; exit 1; }
export GIT_AUTHOR_NAME=Ofir GIT_COMMITTER_NAME=Ofir GIT_AUTHOR_EMAIL=3214133+ODOTAN@users.noreply.github.com GIT_COMMITTER_EMAIL=3214133+ODOTAN@users.noreply.github.com
git commit -q -F /tmp/msg
# the commit itself, not the folder: the version, the change log's top entry and every hash
T=/tmp/pw-check; rm -rf $T; mkdir $T; git archive HEAD | tar x -C $T; ( cd $T && grep -q "PAGE_VERSION = 'v$1'" index.html && [ "$(grep -m1 '^## v' CHANGELOG.md | cut -d' ' -f2)" = "v$1" ] && sha256sum -c RELEASE.sha256 --quiet ) || { echo "THE COMMIT IS WRONG, not pushed"; git reset -q --soft HEAD~1; exit 1; }; echo commit checked
git push -q origin HEAD:main; git fetch -q origin main; git log origin/main --format='%h %an %cn %s' -1; sha256sum -c RELEASE.sha256 --quiet && echo sums ok; sleep 20
S=$(git rev-parse HEAD); for i in $(seq 1 9); do D=$(gh api "repos/ODOTAN/cards/deployments?per_page=1" --jq '.[0]|select(.sha=="'$S'")|.id'); [ -n "$D" ] && R=$(gh api "repos/ODOTAN/cards/deployments/$D/statuses" --jq '.[0].state') && echo "$R" && [ "$R" = success ] && break; sleep 9; done
