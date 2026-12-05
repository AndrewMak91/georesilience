# Git email privacy on GitHub (no-reply address)

Short note on keeping my real email out of commits on GitHub, for reuse in future projects.

Date: 2026-12-05

## Steps

1. GitHub → Settings → Emails: turn on "Keep my email addresses private"
   and "Block command line pushes that expose my email".
2. Copy the no-reply address shown on that page
   (form: `<number>+<username>@users.noreply.github.com`).
3. Set it in git: `git config user.email "<no-reply address>"`
   (add `--global` to apply to every repo) and `git config user.name "<name>"`.
4. Verify: `git config user.email` and `git log -1 --format='%ae'`.

## Notes

- Commits made before this was set keep their old email. History is not rewritten.
- Merge commits made on the GitHub website use the account's email setting, so
  they show the no-reply address.
- Don't write the actual address in this file.