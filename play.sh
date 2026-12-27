#!/bin/bash
cd "$(dirname "$0")/game" && IP=$(ipconfig getifaddr en0) && echo "Mac: http://localhost:8099   Phone on the same Wi-Fi: http://$IP:8099" && exec python3 -m http.server 8099
