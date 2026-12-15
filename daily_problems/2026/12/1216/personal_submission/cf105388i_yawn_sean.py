# Submission link: https://codeforces.com/gym/105388/submission/402248719
def main(): 
    k = II()
    outs = []

    for i in range(1, k + 1):
        outs.append('4')
        outs.append('2 0')
        outs.append(f'1 {i + 1}')
        outs.append(f'-2 {-(2 * i + 1)}')
        outs.append(f'1 {i}')

    print('\n'.join(outs))