#!/bin/bash

echo "Instaluji kalkulačku..."

DIR="$(cd "$(dirname "$0")" && pwd)"
APPIMAGE="Calculator-x86_64.AppImage"

INSTALL_DIR="/opt/kamkumacka"

if [ ! -f "$DIR/$APPIMAGE" ]; then
    echo "Chyba: $APPIMAGE nebyl nalezen!"
    exit 1
fi

# vytvoření složky
sudo mkdir -p "$INSTALL_DIR"

# kopie AppImage
sudo cp "$DIR/$APPIMAGE" "$INSTALL_DIR/kamkumacka.AppImage"
sudo chmod +x "$INSTALL_DIR/kamkumacka.AppImage"

# launcher (spuštění)
echo -e "#!/bin/bash
exec $INSTALL_DIR/kamkumacka.AppImage \"\$@\"" | sudo tee /usr/local/bin/kamkumacka > /dev/null

sudo chmod +x /usr/local/bin/kamkumacka

# uninstall script
echo -e "#!/bin/bash

echo \"Odinstalovávám kamkumacka...\"

sudo rm -rf /opt/kamkumacka
sudo rm -f /usr/local/bin/kamkumacka
sudo rm -f /usr/local/bin/kamkumacka-uninstall

echo \"Hotovo.\"
" | sudo tee /usr/local/bin/kamkumacka-uninstall > /dev/null

sudo chmod +x /usr/local/bin/kamkumacka-uninstall

echo "Hotovo!"
echo "Spuštění: kamkumacka"
echo "Odinstalace: kamkumacka-uninstall"