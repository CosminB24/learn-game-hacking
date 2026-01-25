import pymem
import pymem.process
import struct

testgame_process = pymem.Pymem("testgame.exe")
pm = testgame_process

server_module = pymem.process.module_from_name(testgame_process.process_handle, "client.dll")
server_base_address = server_module.lpBaseOfDll

print(f"client.dll is loaded at: 0x{server_base_address:X}")

#Start following pointer chain
step1_address = server_base_address + 0x01EA2C40

step1_bytes = testgame_process.read_bytes(step1_address, 8)
step1_pointer = struct.unpack("<Q", step1_bytes)[0]

step2_address = step1_pointer + 0x138
print(f"Step 2: 0x{step1_pointer:X} + 0x138 = 0x{step2_address:X}")

step2_bytes = testgame_process.read_bytes(step2_address, 8)
step2_pointer = struct.unpack("<Q", step2_bytes)[0]

step3_address = step2_pointer + 0x0

step3_bytes = testgame_process.read_bytes(step3_address, 8)
step3_pointer = struct.unpack("<Q", step3_bytes)[0]

health_address = step3_pointer + 0x2D8

health_bytes = testgame_process.read_bytes(health_address, 4)
health_value = struct.unpack("<i", health_bytes)[0]

print(f"\nCurrent health is: {health_value}")

new_health = int(input("Enter new health: "))
pm.write_int(health_address, new_health)

new_value = struct.unpack("<i", pm.read_bytes(health_address, 4))[0]
print(f"Health changed to: {new_value}")