#include <cstddef>
#include<cstdio>
#include<vector>
#include<algorithm>

/* Junction records: {row, col, step}. A cell is a junction if, at the moment we
   leave it, at least 3 of its 4 neighbours are open (the one we came from counts). */
std::vector<std::vector<int>> cross_road_point;

/* Move one step forward. Returns {row, col, orientation}; {0,0,0} means blocked.
   pos[2] is the orientation: 0 down, 1 right, 2 up, 3 left (the original code
   used "0-right/1-front/2-left/3-back" relative to the walker, which is the
   same thing expressed in body coordinates). */
std::vector<int> checkNextStep(std::vector<std::vector<int>> map,
                              std::vector<int> current_pos, int &counter) {
    int getN = map.size() - 1;
    int getM = map[0].size() - 1;
    std::vector<std::vector<int>> Postion_list = {{0,0},{0,0},{0,0},{0,0}};

    /* (0,0) is a sentinel: it stands for "out of the map". It must always be a
       wall, otherwise the walk could leave the maze. */
    if (current_pos[0] > 0)   Postion_list[2] = {current_pos[0] - 1, current_pos[1]}; // up
    if (current_pos[0] < getN) Postion_list[0] = {current_pos[0] + 1, current_pos[1]}; // down
    if (current_pos[1] > 0)   Postion_list[3] = {current_pos[0], current_pos[1] - 1}; // left
    if (current_pos[1] < getM) Postion_list[1] = {current_pos[0], current_pos[1] + 1}; // right

    /* Try directions in the order "relative to the current heading", i.e.
       k = 0..3 maps to the absolute direction (k + orientation) % 4. */
    std::vector<std::vector<int>> Adjusted_Position_list(4, {0, 0});
    for (int i = 0; i < 4; i++) {
        Adjusted_Position_list[i] = Postion_list[(i + current_pos[2]) % 4];
    }

    std::vector<int> block(4);
    std::vector<int> renew_pos(3);
    for (int i = 0; i < 4; i++) {
        block[i] = map[Adjusted_Position_list[i][0]][Adjusted_Position_list[i][1]];
    }

    /* Later assignments win, so the block[0] branch (the most preferred
       direction) overrides the others. */
    int libre_road = 0;
    if (block[3] != 0) {
        renew_pos[2] = (current_pos[2] + 2) % 4;
        renew_pos[1] = Adjusted_Position_list[3][1];
        renew_pos[0] = Adjusted_Position_list[3][0];
        libre_road++;
    }
    if (block[2] != 0) {
        renew_pos[2] = (current_pos[2] + 1) % 4;
        renew_pos[1] = Adjusted_Position_list[2][1];
        renew_pos[0] = Adjusted_Position_list[2][0];
        libre_road++;
    }
    if (block[1] != 0) {
        renew_pos[2] = current_pos[2];
        renew_pos[1] = Adjusted_Position_list[1][1];
        renew_pos[0] = Adjusted_Position_list[1][0];
        libre_road++;
    }
    if (block[0] != 0) {
        renew_pos[2] = (current_pos[2] + 3) % 4;
        renew_pos[1] = Adjusted_Position_list[0][1];
        renew_pos[0] = Adjusted_Position_list[0][0];
        libre_road++;
    }
    if (block[0] == 0 && block[1] == 0 && block[2] == 0 && block[3] == 0) return {0, 0, 0};
    if (libre_road > 2) cross_road_point.push_back({current_pos[0], current_pos[1], counter});
    counter++;
    return renew_pos;
}

int main(void) {
    int N, M;
    printf("Enter the size (n*m):");
    scanf("%d %d", &N, &M);

    std::vector<std::vector<int>> maze;
    std::vector<int> exit;
    std::vector<int> entrance;
    std::vector<int> position(3);
    int number;

    printf("Input the maze now.0-wall,1-path,2-entrance,3-exit.\n");
    for (int i = 0; i < N; i++) {
        std::vector<int> mazeLine;
        for (int j = 0; j < M; j++) {
            scanf("%d", &number);
            if (number == 0 || number == 1 || number == 2 || number == 3) {
                mazeLine.push_back(number);
            } else {
                printf("\nMaze can't identify all the numbers you have inputted.");
                return 0;
            }
            if (number == 2) { entrance.push_back(i); entrance.push_back(j); }
            if (number == 3) { exit.push_back(i); exit.push_back(j); }
        }
        maze.push_back(mazeLine);
    }
    if (entrance.size() != 2 || exit.size() != 2) {
        printf("Need exactly one entrance and one exit.\n");
        return 0;
    }
    printf("The maze have successfully initiated.\n");

    int step = 0;
    std::vector<int> Position = {entrance[0], entrance[1], 0};
    std::vector<std::vector<int>> Position_history;

    /* The walk has a finite state: (cell, orientation). If the same state shows
       up twice, the walk is in a cycle and will never reach the exit, so we must
       stop instead of looping forever. 4 * N * M states bound the walk length. */
    std::vector<std::vector<std::vector<char>>> seen(
        N, std::vector<std::vector<char>>(M, std::vector<char>(4, 0)));

    bool closed_loop = false;
    while (true) {
        if (seen[Position[0]][Position[1]][Position[2]]) {
            closed_loop = true;
            break;
        }
        seen[Position[0]][Position[1]][Position[2]] = 1;

        printf("Step%d:(%d,%d)\n", step, Position[0], Position[1]);
        Position_history.push_back({Position[0], Position[1]});
        Position = checkNextStep(maze, Position, step);

        if (Position[0] == exit[0] && Position[1] == exit[1]) {
            printf("Step%d:(%d,%d)\n", step, Position[0], Position[1]);
            break;
        }
        if (Position[0] == entrance[0] && Position[1] == entrance[1]) {
            printf("Step%d:(%d,%d)\n", step, Position[0], Position[1]);
            printf("Go Back to Entrance.The maze may have no solution.\n");
            return 0;
        }
        if (Position[0] == 0 && Position[1] == 0) {
            printf("Step%d:(%d,%d)\n", step, Position[0], Position[1]);
            printf("Totally blocked.The maze may have no solution.\n");
            return 0;
        }
    }
    if (closed_loop) {
        printf("\nThe walk is trapped in a loop and will never reach the exit.\n");
        printf("The maze has a cycle that the fixed turn rule cannot break out of.\n");
        return 0;
    }

    /* ---- Removing the loops ------------------------------------------------
       Two visits to the same junction give a closed excursion [first, last]:
       the walk left that cell and came back. For one cell, the union of every
       pair [a,b] is simply [first_visit, last_visit], so we only need the first
       and the last record of each junction.
       Note: with three visits to one cell the old code recorded both [a,b] and
       [a,c] and subtracted the shared part twice, which is what produced
       negative step counts on sample mazes. Taking the union fixes the parity. */
    std::vector<int> first_at(N * M, -1);
    std::vector<int> last_at(N * M, -1);
    for (size_t i = 0; i < cross_road_point.size(); i++) {
        int id = cross_road_point[i][0] * M + cross_road_point[i][1];
        int s = cross_road_point[i][2];
        if (first_at[id] < 0) first_at[id] = s;
        last_at[id] = s;
    }

    std::vector<std::pair<int, int>> spans; // [lo, hi] per junction cell
    for (int id = 0; id < N * M; id++) {
        if (first_at[id] >= 0 && last_at[id] > first_at[id]) {
            spans.push_back({first_at[id], last_at[id]});
        }
    }
    std::sort(spans.begin(), spans.end());

    /* Merge overlapping or touching spans, then count the steps they cover. */
    std::vector<std::pair<int, int>> merged;
    for (size_t i = 0; i < spans.size(); i++) {
        if (!merged.empty() && spans[i].first <= merged.back().second) {
            if (spans[i].second > merged.back().second) merged.back().second = spans[i].second;
        } else {
            merged.push_back(spans[i]);
        }
    }
    int covered = 0;
    std::vector<char> removed(step + 1, 0); // removed[k]: step k lies inside a loop
    for (size_t i = 0; i < merged.size(); i++) {
        covered += merged[i].second - merged[i].first;
        for (int k = merged[i].first + 1; k < merged[i].second; k++) removed[k] = 1;
    }

    printf("====testing data====\n");
    for (size_t i = 0; i < cross_road_point.size(); i++) {
        printf("(%d,%d) - %d steps\n", cross_road_point[i][0], cross_road_point[i][1],
               cross_road_point[i][2]);
    }
    printf("====testing data====\n");

    /* Redraw the map: a cell is marked X if at least one visit to it was kept. */
    int marked = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            char mark = ' ';                       // wall or unused path
            if (maze[i][j] == 2) mark = 'S';
            else if (maze[i][j] == 3) mark = 'E';
            else if (maze[i][j] != 0) {
                for (size_t k = 0; k < Position_history.size(); k++) {
                    if (Position_history[k][0] == i && Position_history[k][1] == j &&
                        !removed[(int)k]) {
                        mark = 'X';
                        marked++;
                        break;
                    }
                }
            }
            if (mark == 'S') printf("S ");
            else if (mark == 'E') printf("E ");
            else if (mark == 'X') printf("X ");
            else printf("  ");
        }
        printf("\n");
    }

    printf("Steps:%d\n", step);
    printf("Steps after removing loops:%d\n", step - covered);
    printf("Marked cells:%d\n", marked);
    printf("Estimates are based on the fixed turn rule,so they are not the mathematical shortest path.\n");
    return 0;
}
