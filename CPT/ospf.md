# **For OSPF**
Add three 2911 routers: R1, R2 and R3.
Add three switches (2960).
Add three PCs: PC0, PC1 and PC2.
Connect each PC to its switch.
Connect each switch to its respective router's G0/0 interface.
Connect R1 G0/1 to R2 G0/1.
Connect R2 G0/2 to R3 G0/1.
PC configuration:
PC	IP address	Gateway
PC0	192.168.1.2	192.168.1.1
PC1	192.168.2.2	192.168.2.1
PC2	192.168.3.2	192.168.3.1

**Configure router interfaces**
We assign IP addresses to the router interfaces and enable them using no shutdown.

Router 1 (R1)
Open R1 → CLI and enter:
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.12.1 255.255.255.252
no shutdown
exit


Router 2 (R2)
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.2.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.12.2 255.255.255.252
no shutdown
exit

interface gigabitEthernet 0/2
ip address 10.0.23.1 255.255.255.252
no shutdown
exit


Router 3 (R3)
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.3.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.23.2 255.255.255.252
no shutdown
exit

**configure OSPF routing**
Router 1
router ospf 1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0
exit

Router 2
router ospf 1
network 192.168.2.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0
network 10.0.23.0 0.0.0.3 area 0
exit

Router 3
router ospf 1
network 192.168.3.0 0.0.0.255 area 0
network 10.0.23.0 0.0.0.3 area 0
exit

**verfiy working**
show ip ospf neighbor
show ip route
show ip interface brief

on pc0
ping 192.168.3.2
Pseudocode / Working
1. Create a network with three routers.
2. Assign IP addresses to router interfaces.
3. Enable all router interfaces using no shutdown.
4. Start OSPF on each router.
5. Advertise connected networks in Area 0.
6. Routers exchange routing information.
7. OSPF calculates the best path.
8. Verify connectivity using ping.