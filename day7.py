#!/bin/python3

import z3

if __name__ == '__main__':
    solver = z3.Solver()
    equations = []
    variables = {}
    with open('input.txt', 'r') as file:
        for line in file:
            key = line.split(' ')[0].strip()
            if key not in variables:
                variables[key] = z3.RealVector(key, 2)
            
            if 'at' in line:
                line = line.split('at ')[1]
                x = int(line.split(',')[0])
                y = int(line.split(',')[1])

                solver.append(variables[key][0] == x)
                solver.append(variables[key][1] == y)
            elif 'from' in line:
                line = line.split('is ')[1]
                coords = line.split(' from ')[0]
                key2 = line.split(' from ')[1].strip()

                if key2 not in variables:
                    variables[key2] = z3.RealVector(key2, 2)

                dx = int(coords.split(',')[0])
                dy = int(coords.split(',')[1])

                solver.append(variables[key][0] == variables[key2][0] + dx)
                solver.append(variables[key][1] == variables[key2][1] + dy)

            elif 'between' in line:
                line = line.split('between ')[1]
                key2 = line.split(' ')[0].strip()
                key3 = line.split('and ')[1].strip()

                if key2 not in variables:
                    variables[key2] = z3.RealVector(key2, 2)
                if key3 not in variables:
                    variables[key3] = z3.RealVector(key3, 2)

                solver.append(variables[key][0] == (variables[key2][0] + variables[key3][0])/2)
                solver.append(variables[key][1] == (variables[key2][1] + variables[key3][1])/2)
                # solver.append(0 == (variables[key2][0] + variables[key3][0])%2)
                # solver.append(0 == (variables[key2][1] + variables[key3][1])%2)
            else:
                print("error parsing")
                exit(1)

        solver.check()
        # print(solver)

        print('part1: ',end='')
        print(solver.model()[variables["SHOVEL"][0]],end=',')
        print(solver.model()[variables["SHOVEL"][1]])

        print('part2: ',end='')
        print(solver.model()[variables["X"][0]],end=',')
        print(solver.model()[variables["X"][1]])
