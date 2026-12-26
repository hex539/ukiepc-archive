#!/usr/bin/env python3
import subprocess, os, random
from polygenerator import (random_polygon)
from shapely import Polygon

random.seed(5555551)

def generate(n, a, b, scale=5000):

    output = f"{n} {a} {b}\n"

    poly = random_polygon(n)
    poly = [(int(v[0]*scale), int(v[1]*scale)) for v in poly]
    while not Polygon(poly).is_valid:
        poly = random_polygon(n)
        poly = [(int(v[0]*scale), int(v[1]*scale)) for v in poly]

    for v in poly:
        output += str(v[0]) + " " + str(v[1]) + "\n"

    return output


if __name__ == '__main__':
    def random_case(minn=3,maxn=50):
        n=random.randint(minn,maxn)
        a=random.randint(1,n)
        b=random.randint(1,n-1)
        if a <= b:
          b += 1

        return n, a, b

    random_case_count = 25

    # generate random cases with specific parameters:
    cases = [
        # fully random cases
        *[random_case() for _ in range(25)], # 1-25
        *[random_case(100,400) for _ in range(10)], # 26-35
        *[random_case(1000,1000) for _ in range(2)] # 36-37
    ]

    os.makedirs("../data/secret", exist_ok=True) # make data/secret directory if doesn't exist

    test_number = 1
    for i, values in enumerate(cases):
        print(f"generating test {test_number:02d}...")
        n, a, b = values
        path = f"../data/secret/r_{test_number:02d}"
        test_number += 1

        test = generate(n, a, b)
        with open(path + ".in", "w+", newline="\n") as f:
            f.write(test)

        # apply solution to find result
#            answer = subprocess.run(
#                ["py", "../submissions/accepted/am-polylabel.py"],
#                input=test, text=True, capture_output=True)
#
#            with open(path + ".ans", "w+", newline="\n") as f:
#                f.write(answer.stdout)
