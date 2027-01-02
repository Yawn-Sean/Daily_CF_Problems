print("I am Darwinning!" if int(input()) % 2 == 0 else "I lost the game.")


"""
虽然不知道怎么严谨的证, 但是猜出来了结论
sg(1) = 0, sg(2) = 1, sg(3) = 0
对于 sg(2k), 显然可以切分成二奇, 所以 sg(2k) = 1
对于 sg(2k+1), 只能切成一奇一偶, 后手选择"偶", 后手继续赢, sg(2k+1) = 0
"""
