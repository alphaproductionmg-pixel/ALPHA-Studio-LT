#!/usr/bin/env bash
# Rapport d'erreur CI : émet des annotations ::error:: avec les lignes d'erreur
# du log passé en argument, et copie la fin du log dans le résumé du job.
# Utilisation : bash Tools/ci_report.sh <fichier.log>

LOG="${1:-log.txt}"
[ -f "$LOG" ] || { echo "Log introuvable : $LOG"; exit 0; }

# Annotations (limitées : grep -m 10 arrête la recherche après 10 correspondances)
grep -n -m 10 -A 6 -E "CMake Error|fatal error|error:|error LNK|FAILED" "$LOG" 2>/dev/null \
  | head -60 \
  | while IFS= read -r line; do
      clean=$(printf '%s' "$line" | tr -d '\r' | cut -c1-480)
      printf '::error::%s\n' "$clean"
    done

# Fin du log dans le résumé (visible sur la page du run)
{
  echo "### Fin de $LOG"
  '```'
  tail -30 "$LOG" | tr -d '\r'
  '```'
} >> "${GITHUB_STEP_SUMMARY:-/dev/stdout}"

exit 0
