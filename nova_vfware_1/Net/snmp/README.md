# SNMP 

## 1. 

 ipcam  SNMP  `net-snmp` 

1. `SNMPv2c`
2. `SNMPv3`
3.  `scalar`
4.  `table`
5.  `trap / inform`
6.  web 



1. SNMP 
2. 
3. 
4. 
5. 

---

## 2. SNMP 

SNMP  `Simple Network Management Protocol`



1. `GET / GETNEXT / GETBULK`
   - 
2. `SET`
   - 
3. `TRAP / INFORM`
   - 



1. `SNMPv1`
   - 
2. `SNMPv2c`
   -  `community`
   - 
3. `SNMPv3`
   - 
   - 



1. `SNMPv2c`
2. `SNMPv3`
   - `authNoPriv`
   - `authPriv`

---

## 3. 

### 3.1 

 `net-snmp 5.9.5.2`

SNMPv3 / `OpenSSL`

1.  `OpenSSL`
2.  `--with-openssl=internal`



1. `SNMPv3 authPriv` 
2.  `libcrypto.a`
3.  internal openssl  `libcrypto.a` 

### 3.2 

`vfware/Net/snmp` 

1. [`snmp_main.cpp`](./snmp_main.cpp)
   - web  SNMP 
   -  `snmp_start()` / `snmp_update_from_web()` / `snmp_stop()`
2. `core/`
   - [`core/snmp_agent.cpp`](./core/snmp_agent.cpp)
     - SNMP 
     - agent 
     - MIB 
   - [`core/snmp_config.cpp`](./core/snmp_config.cpp)
     - net-snmp 
     - 
     - 
3. `mib/`
   - MIB 
4. `generated/`
   -  `_gen.cpp`
   -  glue code
5. `handlers/`
   - `_impl.h/.cpp`
   - 
6. `tools/`
   -  `mib2c` 

### 3.3 



1. `web cfg -> agent cfg`
   - [`snmp_main.cpp`](./snmp_main.cpp)
2. `agent lifecycle`
   - [`core/snmp_agent.cpp`](./core/snmp_agent.cpp)
3. `net-snmp runtime config`
   - [`core/snmp_config.cpp`](./core/snmp_config.cpp)

MIB 

1. `_gen.cpp`
   -  glue code
   - 
2. `_impl.cpp/.h`
   - 
   - 

---

## 4. 

### 4.1  web 

 `snmp_start()`  web  SNMP 

web  `snmp_update_from_web()`

1.  web 
2.  `snmp_agent_config_t`
3. 
4. 
   - 
   - 
   - 
   - 

### 4.2 

“ SNMP ”



1. `SNMP Enable = false`
2. `SNMP Version = SNMPV2C`
3. `SNMP Port = 161`
4. `Read Community = public`
5. `Write Community = private`
6. `Trap Community = private`
7. `Trap Server Address = 0.0.0.0`
8. `Trap Port = 162`

 `SNMPV3`  `SNMPV3` 

1. `UserName = admin`
2. `Security Level = authPriv`
3. `Auth Algorithm = SHA`
4. `Auth Password = 12345678`
5. `Privacy Algorithm = AES`
6. `Privacy Password = 12345678`



1.  `SNMPV2C` `SNMPV3` 
2. `Trap Server Address = 0.0.0.0` “ trap ”
3.  `0.0.0.0`  `trap2sink`
4.  SNMP trap 



1. 
2.  SNMP `SNMPV2C` 
3.  `SNMPV3` 

### 4.3 



1. `MD5`
2. `SHA`
3. `SHA-224`
4. `SHA-256`
5. `SHA-384`
6. `SHA-512`



1. `DES`
2. `AES`
3. `AES-192`
4. `AES-256`



1. `net-snmp` 
2.  net-snmp 

### 4.4 



1. `scalar`
2.  `table`
3. `notification / trap`
4. `inform` 
5.  table  `set` hook



1. `OBJECT-GROUP`
2. `NOTIFICATION-GROUP`
3. `MODULE-COMPLIANCE`
4. `AGENT-CAPABILITIES`
5. `AUGMENTS`
6. `RowStatus`
7. `StorageType`
8. `MAX-ACCESS read-create`

---

## 5. 

### 5.1  web 



1.  web 
2.  web `GET`
3.  web `SET`
4.  [`snmp_main.cpp`](./snmp_main.cpp)
   -  web  `snmp_agent_config_t`
5.  [`core/snmp_config.cpp`](./core/snmp_config.cpp)
   -  net-snmp 



1. web 
2. [`snmp_config_validate()`](./core/snmp_config.cpp) 

### 5.2  MIB



1.  `mib/*.MIB`
2. 

```bash
bash vfware/Net/snmp/tools/gen_mibs.sh <MIB>
```

3. 
   - `generated/*_gen.cpp`
   - `handlers/*_impl.h`
   - `handlers/*_impl.cpp`
4.  `_impl.cpp/.h` 



1. `_gen.cpp` 
2. `_impl.cpp/.h` 
3.  `_gen.cpp`

### 5.3 



1.  `_impl.cpp`
2. 
3.  `snmp_alarm_register()` 
4. 

### 5.4  MIB 



####  1



1. `scalar`
   - 
2. `table`
   - 
3. `notification`
   - 
4. `web `
   - 
5. ` / `
   -  `SET`

####  2 MIB

 `mib/`  MIB 

1. OID 
2. 
3. `MAX-ACCESS` 
4. table  `INDEX` 
5. notification  `OBJECTS` 



1.  `scalar`
2.  `table`
3.  `RowStatus / AUGMENTS / read-create`

####  3



```bash
bash vfware/Net/snmp/tools/gen_mibs.sh <MIB>
```



1. `generated/*_gen.cpp`
2. `handlers/*_impl.h`
3. `handlers/*_impl.cpp`



1. `_gen.cpp` 
2.  `_impl.cpp`

####  4



1. `scalar`
   -  `get`
   -  `set`
2. `table`
   -  `load`
   -  `free`
   -  `set`
3. `notification`
   -  varbind
   -  trap/inform



1. `notification`  `snmpTrapOID.0`
2. `table`  MIB 
3. `set`  `RESERVE / ACTION / COMMIT / UNDO`

####  5



```bash
g++ -fsyntax-only \
  -I vfware/Include \
  -I vfware/Net/snmp \
  -I vfware/Net/snmp/handlers \
  -I vfware/Net/snmp/generated \
  vfware/Net/snmp/generated/<name>_gen.cpp \
  vfware/Net/snmp/handlers/<name>_impl.cpp
```

####  6



1.  `GET`
2.  `SET`
3.  `trap/inform`
4.  web 



####  7



1.  OID  `snmpwalk`
2.  `snmpset`
3.  trap 
4.  web
   - 
   - 
   - 

####  8 checklist



1. MIB 
2. `_gen.cpp` 
3. `_impl.cpp` 
4.  `snmpTrapOID.0`
5. table 
6. web 
7. SNMPv3 
8.  warning / crash / `Not in time window`

---

## 6. 

### 6.1 



1. `vfware/Include/net-snmp/*`
2.  `libnetsnmp*.a`

 net-snmp 



1. 
2. `SNMPv3 authPriv` 
3. `AES` / `SHA-2` 

### 6.2 SNMPv3 



1. `username`
   - `1..32`
2. `auth_password`
   -  `8`
3. `priv_password`
   -  `8`

### 6.3 SNMPv3 

SNMPv3 

1. `engineID` 
2. persistent 
3. `createUser`  `engineBoots/oldEngineID` 
4. agent  `engine time cache`  authoritative engine 



1. `Not in time window`
2. `Decryption error`

### 6.4 `rwuser`  `auth / priv` 



```conf
rwuser admin auth -V allview
```



1.  `auth`
2.  `authNoPriv`
3.  `authPriv`

“”

```conf
rwuser admin priv -V allview
```



1.  SNMPv3  `rouser`  `rwuser`
2. net-snmp  `rwuser`

### 6.5 Trap 



```conf
trap2sink 192.168.0.21:162 private
```



```conf
trap2sink 192.168.0.21 private 162
```

 net-snmp  `deprecated`

### 6.6  v2 notification  `snmpTrapOID.0`



1. `snmpTrapOID.0`
   - OID: `.1.3.6.1.6.3.1.1.4.1.0`
   -  notification  OID



```text
send_trap: no v2 trapOID varbind provided
```

### 6.7 



1. demo 
2.  trap
3. 
4. 



1. 
2.  glue code
3. 

### 6.8 Trap / Inform 

 net-snmp 



1. `send_v2trap()` “ trap”
2.  net-snmp 
   -  `trap2sink`  trap
   -  `informsink`  inform

 demo  `send_xxx()`  `inform_xxx()` 



1. `trap2sink`
   -  trap 
   -  `v1/v2c` 
2.  `SNMPv3 trap/inform` 
   -  `trap2sink`
   -  `trapsess`  v3 

---

## 7. 



### 7.1 SNMPv2c 

```bash
snmpwalk -v2c -c public <device_ip> 1.3.6.1.4.1.99999
```



```bash
snmpwalk -v2c -c public 192.168.0.47 1.3.6.1.4.1.99999
```

### 7.2 SNMPv3 authNoPriv 

```bash
snmpwalk -v3 -u <user> -l authNoPriv -a <auth_proto> -A <auth_pass> <device_ip> <oid>
```



```bash
snmpwalk -v3 -u admin -l authNoPriv -a MD5 -A 12345678 192.168.0.47 1.3.6.1.4.1.99999.1.1.0
```

### 7.3 SNMPv3 authPriv 

```bash
snmpwalk -v3 -u <user> -l authPriv -a <auth_proto> -A <auth_pass> -x <priv_proto> -X <priv_pass> <device_ip> <oid>
```



```bash
snmpwalk -v3 -u admin -l authPriv -a MD5 -A 12345678 -x AES -X 12345678 192.168.0.47 1.3.6.1.4.1.99999.1.1.0
```

### 7.4 

```bash
snmpset -v2c -c private <device_ip> <oid> i <value>
```



```bash
snmpset -v2c -c private 192.168.0.47 1.3.6.1.4.1.99999.1.2.0 i 10
```

### 7.5 

```bash
snmpwalk -v2c -c public <device_ip> 1.3.6.1.4.1.99999.1.3
```



```bash
snmpwalk -v2c -c public 192.168.0.47 1.3.6.1.4.1.99999.1.3
```

### 7.6  trap



```bash
snmptrapd -f -Lo -On
```

 MIB

```bash
MIBS=+./vfware/Net/snmp/mib/IPCAM-DEMO-MIB snmptrapd -f -Lo
```

### 7.7 

```bash
cat /var/conf/ipcam.conf
cat /mnt/mtd/net-snmp/ipcam.conf
tail -n +1 -f /var/realtek/snmp/snmp.log
```

### 7.8  MIB 

```bash
bash vfware/Net/snmp/tools/gen_mibs.sh IPCAM-DEMO-MIB
```

### 7.9 

```bash
g++ -fsyntax-only \
  -I vfware/Include \
  -I vfware/Net/snmp \
  -I vfware/Net/snmp/handlers \
  -I vfware/Net/snmp/generated \
  vfware/Net/snmp/generated/ipcam_demo_gen.cpp \
  vfware/Net/snmp/handlers/ipcam_demo_impl.cpp
```

---

## 8. 



1.  web 
2.  [`snmp_main.cpp`](./snmp_main.cpp) 
3.  [`snmp_config_validate()`](./core/snmp_config.cpp) 
4.  `/var/conf/ipcam.conf`
5.  `/mnt/mtd/net-snmp/ipcam.conf`
6.  `/var/realtek/snmp/snmp.log`

 `SNMPv3`

1. `engineBoots`
2. `oldEngineID`
3. `createUser / usmUser`
4. `Not in time window`
5. `Decryption error`

---

## 9. 



1.  `off`
2.  `on`
3. web `on -> off`
4. web `off -> on`
5. `SNMPv2c` 
6. `SNMPv3 authNoPriv` 
7. `SNMPv3 authPriv` 
8.  `AuthenMode / EncryptMode` 
9. trap 
10.  MIB  `_impl.cpp` 

---

## 10. 



1. MIB 
2. `_gen.cpp` 
3. `_impl.cpp` 
4. 
   - web 
   - `snmp_config_validate()` 
5. 
6.  SNMPv3 
   - `engineID` 
   - persistent 
   - user cache 
