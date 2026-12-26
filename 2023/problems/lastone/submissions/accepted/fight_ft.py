def timeToDestroy(h, d, t):
    if h % d == 0:
        return (h // d - 1) * t
    else:
        return (h // d) * t

if __name__ == '__main__':
    tmp = input().split(' ')
    h1 = int(tmp[0])
    d1 = int(tmp[1])
    t1 = int(tmp[2])

    tmp = input().split(' ')
    h2 = int(tmp[0])
    d2 = int(tmp[1])
    t2 = int(tmp[2])

    td12 = timeToDestroy(h2, d1, t1)
    td21 = timeToDestroy(h1, d2, t2)

    if td12 == td21:
        print("draw")
    elif td12 < td21:
        print("player one")
    else:
        print("player two")

