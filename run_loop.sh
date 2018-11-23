for card in data/card_*dat; do
    root -b "canvasCleaner.C(\"${card}\")"
done
