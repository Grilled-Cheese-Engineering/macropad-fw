Import("env")
import os

def and_generate_uf2(source, target, env):
    firmware_hex = env.subst("$BUILD_DIR/${PROGNAME}.hex")
    firmware_uf2 = env.subst("$BUILD_DIR/${PROGNAME}.uf2")
    
    # Path to uf2conv (ensure uf2conv.py is in your project or path)
    uf2_cmd = f'python uf2conv.py "{firmware_hex}" -c -f 0xADA52840 -o "{firmware_uf2}"'
    print(f"Generating UF2 for XIAO nRF52840: {firmware_uf2}")
    env.Execute(uf2_cmd)

env.AddPostAction("$BUILD_DIR/${PROGNAME}.hex", and_generate_uf2)