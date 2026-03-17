#include "PathFinder.h"
#include "DxLib.h"
#include <queue>
#include <limits>
#include <algorithm>

void PathFinder::search(Maze& maze, Pos start, Pos goal)
{
   int INF = 2147483647; 

   //dist配列で最短距離を管理
   dist.assign(maze.MAP_H, std::vector<int>(maze.MAP_W, INF));
   prev.assign(maze.MAP_H, std::vector<Pos>(maze.MAP_W, { -1,-1 }));

   path.clear();

   //プリオリティーキューを使用して、コストの小さい順に探索する
   std::priority_queue<
       std::pair<int, Pos>,
       std::vector<std::pair<int, Pos>>,
       std::greater<std::pair<int, Pos>>
   > pq;

   dist[start.y][start.x] = 0;

   pq.push({ 0,start });

   const int dx[4] = { 1,-1,0,0 };
   const int dy[4] = { 0,0,1,-1 };

   while (!pq.empty())
   {
       auto cur = pq.top();
       pq.pop();

       int cost = cur.first;
       Pos p = cur.second;

	   //ゴールに到達したら探索終了
       if (p.x == goal.x && p.y == goal.y) break;
	   
       //すでに記録されている距離より大きい場合は無視
       if (cost > dist[p.y][p.x]) continue;

	   //4方向に移動して、コストを計算
       for (int i = 0; i < 4; i++)
       {
           int nx = p.x + dx[i];
           int ny = p.y + dy[i];

		   if (!maze.inBounds(nx, ny)) continue; //範囲外は無視
		   if (maze.grid[ny][nx] == 0) continue; //壁は無視

           int newCost = cost + 1;

		   //新しいコストがこれまでの距離より小さい場合、距離と経路を更新して、キューに追加
           if (newCost < dist[ny][nx])
           {
               dist[ny][nx] = newCost;
               prev[ny][nx] = p;

               pq.push({ newCost,{nx,ny} });
           }
       }
   }

   Pos cur = goal;

   //ゴールからスタートまでの経路を復元
   while (!(cur.x == start.x && cur.y == start.y))
   {
       path.push_back(cur);

       Pos p = prev[cur.y][cur.x];

       if (p.x == -1) break;

       cur = p;
   }

   path.push_back(start);

   std::reverse(path.begin(), path.end());
}

void PathFinder::draw(Maze& maze)
{
   for (auto& p : path)
   {
       DrawBox( p.x * maze.TILE,p.y * maze.TILE, p.x * maze.TILE + maze.TILE - 1,p.y * maze.TILE + 
           maze.TILE - 1, GetColor(65 ,105 ,225), TRUE);
   }
}