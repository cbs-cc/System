#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>

#define MAX_CITIES 50
#define MAX_NAME_LEN 50
#define INF INT_MAX

// 城市结构体
typedef struct {
    char name[MAX_NAME_LEN];  // 城市名称
    int index;                // 城市索引
} City;

// 图结构体（邻接矩阵）
typedef struct {
    City cities[MAX_CITIES];      // 城市数组
    int distances[MAX_CITIES][MAX_CITIES];  // 邻接矩阵存储距离
    int city_count;               // 当前城市数量
} Graph;

// 路径信息
typedef struct {
    int path[MAX_CITIES];         // 路径数组
    int distance;                 // 总距离
    int count;                    // 路径中城市数量
} PathInfo;

// 初始化图
void initGraph(Graph* graph) {
    graph->city_count = 0;
    for (int i = 0; i < MAX_CITIES; i++) {
        for (int j = 0; j < MAX_CITIES; j++) {
            if (i == j) {
                graph->distances[i][j] = 0;
            }
            else {
                graph->distances[i][j] = INF;
            }
        }
    }
}

// 查找城市索引
int findCityIndex(Graph* graph, const char* city_name) {
    for (int i = 0; i < graph->city_count; i++) {
        if (strcmp(graph->cities[i].name, city_name) == 0) {
            return i;
        }
    }
    return -1;  // 未找到
}

// 添加城市
int addCity(Graph* graph, const char* city_name) {
    if (graph->city_count >= MAX_CITIES) {
        printf("城市数量已达上限！\n");
        return -1;
    }

    if (findCityIndex(graph, city_name) != -1) {
        printf("城市 %s 已存在！\n", city_name);
        return -1;
    }

    strcpy(graph->cities[graph->city_count].name, city_name);
    graph->cities[graph->city_count].index = graph->city_count;
    graph->city_count++;
    printf("成功添加城市: %s\n", city_name);
    return graph->city_count - 1;
}

// 删除城市
int deleteCity(Graph* graph, const char* city_name) {
    int index = findCityIndex(graph, city_name);
    if (index == -1) {
        printf("城市 %s 不存在！\n", city_name);
        return -1;
    }

    // 移动后续城市
    for (int i = index; i < graph->city_count - 1; i++) {
        graph->cities[i] = graph->cities[i + 1];
        graph->cities[i].index = i;
    }

    // 更新邻接矩阵
    for (int i = index; i < graph->city_count - 1; i++) {
        for (int j = 0; j < graph->city_count; j++) {
            graph->distances[i][j] = graph->distances[i + 1][j];
        }
    }

    for (int j = index; j < graph->city_count - 1; j++) {
        for (int i = 0; i < graph->city_count; i++) {
            graph->distances[i][j] = graph->distances[i][j + 1];
        }
    }

    graph->city_count--;
    printf("成功删除城市: %s\n", city_name);
    return 0;
}

// 添加或修改路径（距离）
int addOrUpdateRoute(Graph* graph, const char* city1, const char* city2, int distance) {
    int index1 = findCityIndex(graph, city1);
    int index2 = findCityIndex(graph, city2);

    if (index1 == -1 || index2 == -1) {
        printf("城市不存在！\n");
        return -1;
    }

    if (distance <= 0) {
        printf("距离必须大于0！\n");
        return -1;
    }

    graph->distances[index1][index2] = distance;
    graph->distances[index2][index1] = distance;  // 无向图
    printf("成功设置 %s 到 %s 的距离为: %d\n", city1, city2, distance);
    return 0;
}

// 删除路径
int deleteRoute(Graph* graph, const char* city1, const char* city2) {
    int index1 = findCityIndex(graph, city1);
    int index2 = findCityIndex(graph, city2);

    if (index1 == -1 || index2 == -1) {
        printf("城市不存在！\n");
        return -1;
    }

    graph->distances[index1][index2] = INF;
    graph->distances[index2][index1] = INF;
    printf("成功删除 %s 到 %s 的路径\n", city1, city2);
    return 0;
}

// Dijkstra算法求最短路径
void dijkstra(Graph* graph, int start, int end, PathInfo* path_info) {
    int dist[MAX_CITIES];
    int visited[MAX_CITIES];
    int prev[MAX_CITIES];

    // 初始化
    for (int i = 0; i < graph->city_count; i++) {
        dist[i] = INF;
        visited[i] = 0;
        prev[i] = -1;
    }

    dist[start] = 0;

    for (int i = 0; i < graph->city_count; i++) {
        // 找到未访问的最小距离顶点
        int min_dist = INF;
        int u = -1;

        for (int j = 0; j < graph->city_count; j++) {
            if (!visited[j] && dist[j] < min_dist) {
                min_dist = dist[j];
                u = j;
            }
        }

        if (u == -1 || u == end) break;
        visited[u] = 1;

        // 更新相邻顶点距离
        for (int v = 0; v < graph->city_count; v++) {
            if (!visited[v] && graph->distances[u][v] != INF) {
                int new_dist = dist[u] + graph->distances[u][v];
                if (new_dist < dist[v]) {
                    dist[v] = new_dist;
                    prev[v] = u;
                }
            }
        }
    }

    // 构建路径
    if (dist[end] == INF) {
        path_info->distance = INF;
        path_info->count = 0;
    }
    else {
        path_info->distance = dist[end];

        // 反向追踪路径
        int temp_path[MAX_CITIES];
        int count = 0;
        int current = end;

        while (current != -1) {
            temp_path[count++] = current;
            current = prev[current];
        }

        // 反转路径
        path_info->count = count;
        for (int i = 0; i < count; i++) {
            path_info->path[i] = temp_path[count - 1 - i];
        }
    }
}

// 查询最短路径
void queryShortestPath(Graph* graph) {
    char city1[MAX_NAME_LEN], city2[MAX_NAME_LEN];

    printf("请输入起点城市: ");
    scanf("%s", city1);
    printf("请输入终点城市: ");
    scanf("%s", city2);

    int start = findCityIndex(graph, city1);
    int end = findCityIndex(graph, city2);

    if (start == -1 || end == -1) {
        printf("城市不存在！\n");
        return;
    }

    PathInfo path_info;
    dijkstra(graph, start, end, &path_info);

    if (path_info.distance == INF) {
        printf("从 %s 到 %s 没有可达路径！\n", city1, city2);
    }
    else {
        printf("\n================== 路径查询结果 ==================\n");
        printf("起点: %s\n终点: %s\n", city1, city2);
        printf("最短距离: %d\n", path_info.distance);
        printf("路径: ");

        for (int i = 0; i < path_info.count; i++) {
            printf("%s", graph->cities[path_info.path[i]].name);
            if (i < path_info.count - 1) {
                printf(" -> ");
            }
        }
        printf("\n================================================\n");
    }
}

// 显示所有城市
void displayAllCities(Graph* graph) {
    printf("\n================== 城市列表 ==================\n");
    for (int i = 0; i < graph->city_count; i++) {
        printf("%d. %s\n", i + 1, graph->cities[i].name);
    }
    printf("城市总数: %d\n", graph->city_count);
    printf("==============================================\n");
}

// 显示所有路径
void displayAllRoutes(Graph* graph) {
    printf("\n================== 路径列表 ==================\n");
    int route_count = 0;

    for (int i = 0; i < graph->city_count; i++) {
        for (int j = i + 1; j < graph->city_count; j++) {
            if (graph->distances[i][j] != INF && graph->distances[i][j] > 0) {
                printf("%s <-> %s : %d\n",
                    graph->cities[i].name,
                    graph->cities[j].name,
                    graph->distances[i][j]);
                route_count++;
            }
        }
    }
    printf("路径总数: %d\n", route_count);
    printf("==============================================\n");
}

// 保存数据到文件
void saveToFile(Graph* graph, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("无法打开文件 %s\n", filename);
        return;
    }

    // 保存城市信息
    fprintf(file, "%d\n", graph->city_count);
    for (int i = 0; i < graph->city_count; i++) {
        fprintf(file, "%s\n", graph->cities[i].name);
    }

    // 保存路径信息
    int route_count = 0;
    for (int i = 0; i < graph->city_count; i++) {
        for (int j = i + 1; j < graph->city_count; j++) {
            if (graph->distances[i][j] != INF) {
                route_count++;
            }
        }
    }

    fprintf(file, "%d\n", route_count);
    for (int i = 0; i < graph->city_count; i++) {
        for (int j = i + 1; j < graph->city_count; j++) {
            if (graph->distances[i][j] != INF) {
                fprintf(file, "%d %d %d\n", i, j, graph->distances[i][j]);
            }
        }
    }

    fclose(file);
    printf("数据已保存到文件: %s\n", filename);
}

// 从文件加载数据
void loadFromFile(Graph* graph, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("无法打开文件 %s\n", filename);
        return;
    }

    initGraph(graph);

    // 读取城市信息
    int city_count;
    fscanf(file, "%d\n", &city_count);

    for (int i = 0; i < city_count; i++) {
        char city_name[MAX_NAME_LEN];
        fgets(city_name, MAX_NAME_LEN, file);
        city_name[strcspn(city_name, "\n")] = '\0';
        addCity(graph, city_name);
    }

    // 读取路径信息
    int route_count;
    fscanf(file, "%d\n", &route_count);

    for (int i = 0; i < route_count; i++) {
        int city1_index, city2_index, distance;
        fscanf(file, "%d %d %d\n", &city1_index, &city2_index, &distance);
        if (city1_index < graph->city_count && city2_index < graph->city_count) {
            graph->distances[city1_index][city2_index] = distance;
            graph->distances[city2_index][city1_index] = distance;
        }
    }

    fclose(file);
    printf("数据已从文件 %s 加载\n", filename);
}

// 显示菜单
void displayMenu() {
    printf("\n========== 交通咨询系统 ==========\n");
    printf("1. 添加城市\n");
    printf("2. 删除城市\n");
    printf("3. 添加/修改路径\n");
    printf("4. 删除路径\n");
    printf("5. 查询最短路径\n");
    printf("6. 显示所有城市\n");
    printf("7. 显示所有路径\n");
    printf("8. 保存数据到文件\n");
    printf("9. 从文件加载数据\n");
    printf("0. 退出系统\n");
    printf("==================================\n");
    printf("请选择操作 (0-9): ");
}

// 主函数
int main() {
    Graph graph;
    initGraph(&graph);

    // 添加示例数据
    addCity(&graph, "北京");
    addCity(&graph, "上海");
    addCity(&graph, "广州");
    addCity(&graph, "深圳");
    addCity(&graph, "武汉");

    addOrUpdateRoute(&graph, "北京", "上海", 1200);
    addOrUpdateRoute(&graph, "北京", "武汉", 1000);
    addOrUpdateRoute(&graph, "上海", "广州", 1500);
    addOrUpdateRoute(&graph, "广州", "深圳", 200);
    addOrUpdateRoute(&graph, "武汉", "广州", 800);
    addOrUpdateRoute(&graph, "武汉", "深圳", 1000);

    int choice;
    char city1[MAX_NAME_LEN], city2[MAX_NAME_LEN];
    int distance;

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
        case 0:
            printf("感谢使用交通咨询系统，再见！\n");
            return 0;

        case 1:
            printf("请输入城市名称: ");
            scanf("%s", city1);
            addCity(&graph, city1);
            break;

        case 2:
            printf("请输入要删除的城市名称: ");
            scanf("%s", city1);
            deleteCity(&graph, city1);
            break;

        case 3:
            printf("请输入第一个城市: ");
            scanf("%s", city1);
            printf("请输入第二个城市: ");
            scanf("%s", city2);
            printf("请输入距离: ");
            scanf("%d", &distance);
            addOrUpdateRoute(&graph, city1, city2, distance);
            break;

        case 4:
            printf("请输入第一个城市: ");
            scanf("%s", city1);
            printf("请输入第二个城市: ");
            scanf("%s", city2);
            deleteRoute(&graph, city1, city2);
            break;

        case 5:
            queryShortestPath(&graph);
            break;

        case 6:
            displayAllCities(&graph);
            break;

        case 7:
            displayAllRoutes(&graph);
            break;

        case 8:
            printf("请输入文件名: ");
            scanf("%s", city1);
            saveToFile(&graph, city1);
            break;

        case 9:
            printf("请输入文件名: ");
            scanf("%s", city1);
            loadFromFile(&graph, city1);
            break;

        default:
            printf("无效的选择，请重新输入！\n");
        }
    }

    return 0;
}