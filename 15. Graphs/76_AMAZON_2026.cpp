/* Q. 
A factory has n stations, numbered 0 to n-1. Station i holds packages worth value[i]. A robot moves only along one-way conveyor belts (edges[i] = [u, v]), and the belts never form a loop (i.e., they form a Directed Acyclic Graph or DAG). A robot starts at station s and has to end at station t. It collects the packages at every station it visits.
Return the maximum value the robot can collect. If t can't be reached from s, return -1.

n = 5
value = [3, 2, 5, 1, 4]
edges = [[0,1], [0,2], [1,3], [2,3], [3,4], [1,4]]
s = 0
t = 4

The problem asks us to find the maximum sum of node values along any valid path from source s to destination t in a Directed Acyclic Graph (DAG)
*/