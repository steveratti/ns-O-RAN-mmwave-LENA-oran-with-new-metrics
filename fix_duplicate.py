import os, re

f = "scratch/scenario-zero-with_parallel_loging.cc"
with open(f, "r") as file:
    c = file.read()

# Pattern to find and remove the OLD buggy traffic block exactly
pattern = r"// Install and start applications\s*// On the remoteHost.*?sinkApp\.Start\(Seconds\(0\)\);"

if re.search(pattern, c, re.DOTALL):
    c = re.sub(pattern, "// [PhD Patch] Old conflicting traffic loop cleanly removed.", c, count=1, flags=re.DOTALL)
    with open(f, "w") as file:
        file.write(c)
    print("SUCCESS: Old conflicting traffic loop deleted. Redeclaration error fixed!")
else:
    print("WARNING: Old traffic block not found. File may require manual cleanup.")
