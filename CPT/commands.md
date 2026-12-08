**Wildcard mask = 255.255.255.255 − Subnet mask.**

IP addressing table
Device	IP address	Subnet mask	Gateway
PC0	192.168.1.10	255.255.255.192	192.168.1.1
PC1	192.168.1.11	255.255.255.192	192.168.1.1
PC2	192.168.1.70	255.255.255.192	192.168.1.65
PC3	192.168.1.71	255.255.255.192	192.168.1.65
Connect:
- Router G0/0 to Switch 1.
- Router G0/1 to Switch 2.
- Two PCs to each switch.

From	Port	        To	        Port
PC0	    FastEthernet0	Switch0	    Fa0/1
PC1	    FastEthernet0	Switch0	    Fa0/2
Switch0	Fa0/24	        Router	    G0/0
PC2	    FastEthernet0	Switch1	    Fa0/1
PC3	    FastEthernet0	Switch1	    Fa0/2
Switch1	Fa0/24	        Router	    G0/1

**Router CLI**
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.192
no shutdown
exit

interface gigabitEthernet 0/1
ip address 192.168.1.65 255.255.255.192
no shutdown
exit

end
write

5. Configure PC0
Where to enter
 Click PC0 → Desktop → IP Configuration.

Enter:
PC0 – IP Configuration

Enter these values in the IPv4 section.
Field	Value
IP Address	192.168.1.10
Subnet Mask	255.255.255.192
Default Gateway	192.168.1.1
DNS Server	Leave blank


6. Configure PC1
Click PC1 → Desktop → IP Configuration.
Field	Value
IP Address	192.168.1.11
Subnet Mask	255.255.255.192
Default Gateway	192.168.1.1
DNS Server	Leave blank

7. Configure PC2
Click PC2 → Desktop → IP Configuration.
Field	Value
IP Address	192.168.1.70
Subnet Mask	255.255.255.192
Default Gateway	192.168.1.65
DNS Server	Leave blank

8. Configure PC3
Click PC3 → Desktop → IP Configuration.
Field	Value
IP Address	192.168.1.71
Subnet Mask	255.255.255.192
Default Gateway	192.168.1.65
DNS Server	Leave blank

9. Verify the configuration
Now we will test whether the two subnets can communicate.

Test 1: Check PC0's IP address
1. Click PC0.
2. Open Desktop.
3. Open Command Prompt.
4. Enter:
ipconfig

From PC0's Command Prompt:
ping 192.168.1.11

From PC0's Command Prompt:
ping 192.168.1.70

Test 4: Ping the other PC in Subnet 2
ping 192.168.1.71

Router verification commands
show ip interface brief
Check routing table:
show ip route
Check the running configuration:
show running-config