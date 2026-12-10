#!/usr/bin/env bash

echo "[LetoAPI] Собираем проект..."
set -e

(
    cd "$(dirname "$0")" || exit 1

    case "$(uname -s)" in
        Darwin) ./preset_setup.sh LetoAPI macos-debug ;;
        *)      ./preset_setup.sh LetoAPI linux-debug ;;
    esac

    ./preset_setup.sh LetoAPI stm32f411xe-debug
)
