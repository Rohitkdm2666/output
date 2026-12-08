Part A – Wired Network Setup
1. Add devices in Cisco Packet Tracer
1. Open Cisco Packet Tracer.
2. Add 1 Switch (2960).
3. Add 4 PCs (PC0, PC1, PC2, PC3).
4. Select Connections → Copper Straight-Through.
5. Connect:
Device	Switch Port
PC0	Fa0/1
PC1	Fa0/2
PC2	Fa0/3
PC3	Fa0/4

2. Assign IP addresses
For each PC: Click PC → Desktop → IP Configuration.
PC	IP Address	Subnet Mask
PC0	192.168.1.1	255.255.255.0
PC1	192.168.1.2	255.255.255.0
PC2	192.168.1.3	255.255.255.0
PC3	192.168.1.4	255.255.255.0

Default Gateway: Leave blank.
3. Test connectivity
PC0 → Desktop → Command Prompt.
ping 192.168.1.2
ping 192.168.1.3
ping 192.168.1.4



Part B – Wireless Network Setup
1. Add devices
1. Add 1 Access Point (AccessPoint-PT).
2. Add 2 Laptops.
3. Add 1 Switch (2960).
4. Connect Access Point to Switch using Copper Straight-Through cable.
2. Configure Access Point
1. Click Access Point → Config.
2. Select Wireless.
3. Set SSID: MyNetwork.
4. Set Authentication: WPA2-PSK (if available).
5. Set Password: 12345678.
3. Connect laptops
1. Click Laptop0 → Desktop → PC Wireless.
2. Select MyNetwork.
3. Enter password.
4. Repeat for Laptop1.
4. Assign IP addresses
Laptop → Desktop → IP Configuration.
Laptop	IP Address	Subnet Mask
Laptop0	192.168.1.10	255.255.255.0
Laptop1	192.168.1.11	255.255.255.0

5. Test connectivity
Laptop0 → Desktop → Command Prompt.
ping 192.168.1.11



Part C – Networking Commands
Open PC → Desktop → Command Prompt.
Command	Purpose
ping 192.168.1.2	Test connectivity
ipconfig	Display IP configuration
arp -a	Display ARP table
netstat	Display network connections
nslookup google.com	DNS lookup
tracert 8.8.8.8	Trace network route
route	Display routing information
pathping 8.8.8.8	Analyse packet loss and route
nbtstat -n	Display NetBIOS information
nmap 192.168.1.1	Scan devices and ports

Note: Packet Tracer supports only some of these commands. For unsupported commands (pathping, nbtstat, nmap), use Windows Command Prompt on your computer. ifconfig and traceroute are Linux commands; use ipconfig and tracert on Windows.

Part D – Switch Configuration
1. Add devices
1. Add 1 Switch (2960).
2. Add 2 PCs.
3. Connect both PCs to the switch using Copper Straight-Through cables.
2. Assign IP addresses
PC	IP Address	Subnet Mask
PC0	192.168.2.1	255.255.255.0
PC1	192.168.2.2	255.255.255.0

3. Configure switch
Click Switch → CLI.

Enter:
enable
configure terminal
hostname S1

vlan 10
name STUDENT
exit

interface fastEthernet 0/1
switchport mode access
switchport access vlan 10
no shutdown
exit

interface fastEthernet 0/2
switchport mode access
switchport access vlan 10
no shutdown
exit

end


4. Verify configuration
show vlan brief
show interfaces status
show running-config


5. Test connectivity
PC0 → Desktop → Command Prompt.
ping 192.168.2.2



Part E – Router Configuration
1. Add devices
1. Add 1 Router (2911).
2. Add 1 Switch (2960).
3. Add 2 PCs.
4. Connect Router GigabitEthernet0/0 to Switch Fa0/24.
5. Connect PC0 to Switch Fa0/1.
6. Connect PC1 to Switch Fa0/2.
2. Assign IP addresses
Device	IP Address	Subnet Mask	Gateway
PC0	192.168.3.1	255.255.255.0	192.168.3.254
PC1	192.168.3.2	255.255.255.0	192.168.3.254

3. Configure router
Click Router → CLI.
enable
configure terminal
hostname R1

interface gigabitEthernet 0/0
ip address 192.168.3.254 255.255.255.0
no shutdown
exit

end


4. Verify router
show ip interface brief
show running-config
show ip route


5. Test connectivity
From PC0:
ping 192.168.3.2
ping 192.168.3.254