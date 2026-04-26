#!/bin/bash

echo "Instaluji profiling..."

DIR="$(cd "$(dirname "$0")" && pwd)"

if [ ! -f "$DIR/profiling" ]; then
    echo "Chyba: profiling nebyl nalezen!"
    exit 1
fi

if [ ! -f "$DIR/uninstall.sh" ]; then
    echo "Chyba: uninstall.sh nebyl nalezen!"
    exit 1
fi

sudo cp "$DIR/profiling" /usr/local/bin/profiling
sudo cp "$DIR/uninstall.sh" /usr/local/bin/profiling-uninstall

sudo chmod +x /usr/local/bin/profiling
sudo chmod +x /usr/local/bin/profiling-uninstall

echo "Hotovo!"
echo "Spusť: profiling"
echo "Odinstalace: profiling-uninstall"