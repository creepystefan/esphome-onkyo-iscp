# esphome-onkyo-iscp
ESPHome - Control Onkyo over ISCP over IP Network


```yaml
external_components:
  - source: github://nebulous/esphome-uart-link
  - source: github://creepystefan//esphome-onkyo-iscp

tcp_uart:
  - id: onkyo_tcp
    role: client
    host: xxx.xxx.xxx.xxx  # IP Address of your Onkyo
    port: 60128       # allways 60128, validate on 60128 

switch:
  - platform: onkyo_iscp
    id: onkyo_power
    name: "Onkyo Power"
    type: power   # optional, da Standardwert

  - platform: onkyo_iscp
    id: onkyo_mute
    name: "Onkyo Mute"
    type: mute

number:
  - platform: onkyo_iscp
    id: onkyo_volume
    name: "Onkyo Volume"
    min_value: 0
    max_value: 80   # Je nach Receiver-Modell ggf. 100 (0x64) oder 200 (0xC8) für 0.5-dB-Schritte
    step: 1

select:
  - platform: onkyo_iscp
    id: onkyo_input
    name: "Onkyo Input"
    # Optional: Nur die Eingänge anzeigen, die du tatsächlich nutzt
    options:
      - "TV"
      - "BD/DVD"
      - "STRM BOX"
      - "NET"
      - "BLUETOOTH"
      - "VIDEO1"
      - "CBL/SAT"
      - "GAME"
      - "AUX"
      - "PHONO"
      - "FM"
```

- helpfull Links
https://sudonull.com/post/9179-Onkyos-ISCP-eISCP-protocol-control-of-Onkyo-devices-over-the-network
