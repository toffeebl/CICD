#!/bin/bash
URL="https://api.telegram.org/bot7478805562:AAHXO4PbpsQrqj2cb_2qw1jSIKIerrQNVTU/sendMessage"
TEXT=$1
CHAT_ID="5270610703"

curl -s -d "chat_id=$CHAT_ID&disable_web_page_preview=1&text=$TEXT" $URL > /dev/null
