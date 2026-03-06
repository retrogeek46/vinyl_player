import os

Import("env")

# This script parses the .env file and adds its contents as build flags
# It allows us to keep sensitive info out of the source code

dotenv_path = os.path.join(env.get("PROJECT_DIR"), ".env")

if os.path.exists(dotenv_path):
    print(f"Reading environment variables from {dotenv_path}")
    with open(dotenv_path) as f:
        for line in f:
            # Skip empty lines and comments
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            
            # Split key=value
            if "=" in line:
                key, value = line.split("=", 1)
                key = key.strip()
                value = value.strip().strip('"').strip("'")
                
                # Append to build flags so they are available as macros
                env.Append(BUILD_FLAGS=[
                    f'-D{key}=\\"{value}\\"'
                ])
else:
    print("Warning: .env file not found!")
