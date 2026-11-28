#!/system/bin/sh
if [ -f /nvdata/APCFG/APRDEB/BT_Addr ]; then
    BT_MAC=$(od -An -tx1 -N6 /nvdata/APCFG/APRDEB/BT_Addr | tr -s " " ":" | sed "s/^://;s/:$//")
    if [ -n "$BT_MAC" ] && [ "$BT_MAC" != "00:00:00:00:00:00" ]; then
        setprop persist.service.bdroid.bdaddr "$BT_MAC"
    fi
fi
