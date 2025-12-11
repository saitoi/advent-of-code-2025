with open("input.txt", "r") as f:
    lines: list[str] = f.readlines()
val: int = 50
passwd: int = 0
for l in lines:
    val += -int(l[1:]) if l[0] == 'L' else int(l[1:])
    val %= 100
    if (val == 0):
        passwd += 1
print(passwd)
