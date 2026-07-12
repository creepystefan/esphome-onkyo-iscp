# esphome-onkyo-iscp
ESPHome - Control Onkyo over ISCP over IP Network


```yaml
external_components:
  - source: github://nebulous/esphome-uart-link

uart_tcp_client:
  - id: onkyo
    host: 192.168.150.18
    port: 60128
    rx_buffer_size: 4096       # ring buffer size (default 4096)
    reconnect_interval: 5s     # auto-reconnect on disconnect (default 5s)
    stall_timeout: 15s         # force reconnect after silence (default 15s, 0 to disable)


  - platform: template
    name: "onkyo on"
    on_press:
      - uart.write:
          id: onkyo
          data: [0x49, 0x53, 0x43, 0x50, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x07, 0x01, 0x00, 0x00, 0x00,
          0x21, 0x31, 0x50, 0x57, 0x52, 0x30, 0x31, 0x0D]
      - logger.log: onkyo on
  - platform: template
    name: "onkyo off"
    on_press:
      - uart.write:
          id: onkyo
          data: [0x49, 0x53, 0x43, 0x50, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x07, 0x01, 0x00, 0x00, 0x00,
          0x21, 0x31, 0x50, 0x57, 0x52, 0x30, 0x30, 0x0D]
      - logger.log: onkyo off
```

- helpfull Links
https://sudonull.com/post/9179-Onkyos-ISCP-eISCP-protocol-control-of-Onkyo-devices-over-the-network
