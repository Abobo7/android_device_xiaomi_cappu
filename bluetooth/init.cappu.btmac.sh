#!/vendor/bin/sh
if [ -f /nvdata/APCFG/APRDEB/BT_Addr ]; then
    BT_MAC=$(/vendor/bin/od -An -tx1 -N6 /nvdata/APCFG/APRDEB/BT_Addr | /vendor/bin/tr -s " " ":" | /vendor/bin/sed "s/^://;s/:$//")
    if [ -n "$BT_MAC" ] && [ "$BT_MAC" != "00:00:00:00:00:00" ]; then
        echo "$BT_MAC" > /data/vendor/bluetooth/bdaddr
        /vendor/bin/chmod 0644 /data/vendor/bluetooth/bdaddr
        /vendor/bin/setprop ro.bt.bdaddr_path /data/vendor/bluetooth/bdaddr
    fi
fi
