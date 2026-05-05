with open("naraka/ditthogha.py", "r") as f:
    content = f.read()

import re

# Remove EpigeneticClockGate class
content = re.sub(r'class EpigeneticClockGate\(MáyChém\):.*?(?=class |def )', '', content, flags=re.DOTALL)
# Remove SomaticAtrophyGate class
content = re.sub(r'class SomaticAtrophyGate\(MáyChém\):.*?(?=class |def )', '', content, flags=re.DOTALL)

with open("naraka/ditthogha.py", "w") as f:
    f.write(content)

