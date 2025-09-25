from collections import defaultdict

#Đọc đồ thị từ file
def read_graph(filename):
    with open(filename, 'r') as file:
        n, m = map(int, file.readline().split())
        edges = []
        adj = defaultdict(list)

        for _ in range(m):
            u, v = map(int, file.readline().split())
            adj[u].append(v)
            adj[v].append(u)
            edges.append((u, v))
        
    return n, m, adj, edges

#Kiểm tra tính liên thông(DFS)
def is_connected(n, adj):
    visited = [False] * (n + 1)
    
    def dfs(v):
        visited[v] = True
        for neighbor in adj[v]:
            if not visited[neighbor]:
                dfs(neighbor)

#Bắt đầu từ đỉnh đầu tiên có cạnh
    start = -1
    for i in range(1, n + 1):
        if adj[i]:
            start = i
            break

    if start == -1:
        return False  # Đồ thị rỗng
    
    dfs(start)

#Kiểm tra tất cả các đỉnh có cạnh đã được thăm
    for i in range(1, n + 1):
        if adj[i] and not visited[i]:
            return False
    
    return True

#Kiểm tra Euler và tìm chu trình hoặc đường đi Euler
def euler_path_or_cycle(n, adj):
    if not is_connected(n, adj):
        return "Đồ thị không liên thông, không có chu trình hoặc đường đi Euler"

    odd_degree = [v for v in range(1, n + 1) if len(adj[v]) % 2 == 1]

    if len(odd_degree) == 0:
        return "Đồ thị có chu trình Euler", find_euler(adj, odd_degree[0] if odd_degree else 1)
    elif len(odd_degree) == 2:
        return "Đồ thị có đường đi Euler", find_euler(adj, odd_degree[0])
    else:
        return "Đồ thị không có chu trình hoặc đường đi Euler"

#Thuật toán Hierholzer tìm chu trình / đường đi Euler
def find_euler(adj, start):
    stack = [start]
    path = []
    while stack:
        v = stack[-1]
        if adj[v]:
            u = adj[v].pop()
            adj[u].remove(v)
            stack.append(u)
        else:
            path.append(stack.pop())
    return path[::-1]

#Tìm cách thêm ít cạnh để có chu trình Euler
def add_edges_for_euler(n, adj):
    odd_degree = [v for v in range(1, n + 1) if len(adj[v]) % 2 == 1]
    pairs = []

    while odd_degree:
        u = odd_degree.pop()
        v = odd_degree.pop()
        adj[u].append(v)
        adj[v].append(u)
        pairs.append((u, v))
    
    return pairs

#Main
if __name__ == "__main__":
    filename = "dothi3.inp"
    n, m, adj, edges = read_graph(filename)

#Bài 1
    result, path = euler_path_or_cycle(n, adj.copy())
    print(result)
    if path:
        print("Đường đi:", path)

#Bài 2
    additional_edges = add_edges_for_euler(n, adj)
    print("Các cạnh cần thêm để có chu trình Euler:", additional_edges)
