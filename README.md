## pseudografik ASCII Flowchart
**Pastikan modul gnss sudah dikonfigurasi ulang dan flash permanent!**
> Baudrate    : 115200
> Update Hz   : 10hz
> Time Update : 100ms

```
           System Start
                |
                v
         Init GNSS Driver
                |
                v
   Config UART & GNSS (UBX mode)
                |
                v
    Start GNSS Read Task (loop)
                |
                v
        Read Data from UART
                |
                v
         Detect Data Format
                |
                v
           UBX NAV-PVT
                |
                v
         Parse UBX NAV-PVT
                |
                v
      Map to GNSSLocation_data
                |
                v
      Callback to App Layer
                |
                v
       App: Log/Display Data 
```
