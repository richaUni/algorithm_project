// group members : long, ming, hamza
//
// Coding by long
//
// Intuitive solution
#include<vector>
using std::vector;
#include<limits>
#include<iostream>
#include <random>
#include <cmath>
int countIsland(vector<vector<bool>>& searched, vector<vector<int>>& grid, size_t x, size_t y);
void rootGenerator(vector<vector<int>> root, vector<vector<int>>& map);
void rootGrowing(int x, int y, vector<vector<int>>& map,std::mt19937& gen, double p);
int max(int a ,int b)
{
	return (a>b)?a:b;
}

int maxAreaOfIsland(vector<vector<int>>& grid)
{
	int maxCount = std::numeric_limits<int>::min();
	size_t colsize = grid.size();
	size_t rowsize = grid[0].size();
	vector<vector<bool>> searched(colsize,vector<bool>(rowsize,false))   ; 
	for(size_t i =0; i < colsize;i++)
	{
		for(size_t j =0; j< rowsize; j++)
		{
			if(searched[i][j])
			{
				continue;
			}
			if(grid[i][j] == 1)
			{
				maxCount = max(maxCount,countIsland(searched,grid,i,j))	;
			}
		}
	}
	if(maxCount == std::numeric_limits<int>::min()) maxCount = 0;
	return maxCount;
}
int countIsland(vector<vector<bool>>& searched, vector<vector<int>>& grid, size_t x, size_t y)
{
	// if(searched[x][y] || grid[x][y] == 0 || x>=grid.size() || y>= grid[0].size() || x<0 || y<0 )
	// {
	// 	return 0;
	// }
	// use demorgran to handle out of bound error (segmentation fault), only realized that after ran the codes with above condition
	if(!(x>=0 && y>=0 && x<grid.size() && y<grid[0].size() && !searched[x][y] && grid[x][y] ==1))
	{
		return 0; 
	}
	// std::cout<<"i:" <<x <<"\t j:" <<y <<'\n';
	int count =0;
	count+=1;
	searched[x][y]= true;
	count+= countIsland(searched,grid,x,y+1);
	count+= countIsland(searched,grid,x+1,y);
	count+= countIsland(searched,grid,x,y-1);
	count+= countIsland(searched,grid,x-1,y);
	return count;

}
vector<vector<int>> mapGenerator(size_t rows,size_t cols) // count of rows and count of coloumns
{
	//defining random generator :
	vector<vector<int>> map(rows, vector<int>(cols));
	std::random_device rd;
	std::mt19937 gen(rd());
	//defining mean and variance
	double mean = rows/2; // u = rows/2
	double variance = 1; // if size of the matrix is 10x10, then mean = 5, and variance =1;
	//defining distribution
	std::normal_distribution<double> dist(mean,variance);
	int islandCount =  static_cast<int>(std::lround(dist(gen)));
	vector<vector<int>> root;
	for (int i = 0; i < islandCount && root.size() < rows * cols;)
	{
		int i_x = std::uniform_int_distribution<int>(0, rows - 1)(gen);
		int i_y = std::uniform_int_distribution<int>(0, cols - 1)(gen);
		bool duplicate = false;
		for (const auto& coordinates : root)
		{
			if (i_x == coordinates[0] && i_y == coordinates[1])
			{
				duplicate = true;
				break;
			}
		}
		if (!duplicate)
		{
			root.push_back({i_x, i_y});
			++i;
		}
	}
	rootGenerator(root,map);
	return map;
}
void rootGenerator(vector<vector<int>> root, vector<vector<int>>& map)
{
	std::random_device rd;
	std::mt19937 gen(rd());
	for(int i =0 ; i< root.size(); i++)
	{
		int x = root[i][0];
		int y =root[i][1];
		// map's x and y is determine by the roo; example : root = [(2,3), (4,3)] maps first root is in (2,3)
		rootGrowing(x,y,map,gen,0.8);// p =0.8
	}
}
//using dfs with probability(bernoulli) to determine if x and y should be island or water
void rootGrowing(int x, int y, vector<vector<int>>& map,std::mt19937& gen, double p)
{
	if (x < 0 || x >= map.size() || y < 0 ||
	    y >= map[x].size() || map[x][y] == 1)
	{return;}
	std::bernoulli_distribution dist(p);
	if(!dist(gen))
	{
		return;
	}
	map[x][y] =1;
	//we can modify the p by random as well
	rootGrowing(x+1,y,map,gen,p-0.1);
	rootGrowing(x-1,y,map,gen,p-0.1);
	rootGrowing(x,y+1,map,gen,p-0.1);
	rootGrowing(x,y-1,map,gen,p-0.1);
}
int main()
{
	vector<vector<int>> g = { {0,0,0,0,0},
				  {1,1,1,1,1}};
	std::cout<< maxAreaOfIsland(g)<<'\n';
	g = {{1,1,1,0,0},
	     {0,1,1,1,0}};

	std::cout<< maxAreaOfIsland(g)<<'\n';
	vector<vector<int>> g2 ={{0,1,1,1,0,0,0,0,0,0},
				 {1,1,1,0,1,1,0,0,1,1},
				 {0,0,0,0,0,1,0,0,1,1},
				 {0,0,0,0,0,1,1,1,1,1}};

	std::cout<< maxAreaOfIsland(g2)<<'\n';

	// All water: expected 0
    g = {{0, 0},
         {0, 0}};
    std::cout << maxAreaOfIsland(g) << '\n';

    // Single land cell: expected 1
    g = {{1}};
    std::cout << maxAreaOfIsland(g) << '\n';

    // Diagonal land: expected 1
    g = {{1, 0},
         {0, 1}};
    std::cout << maxAreaOfIsland(g) << '\n';

    // All land: expected 4
    g = {{1, 1},
         {1, 1}};
    std::cout << maxAreaOfIsland(g) << '\n';

	vector<vector<int>> map = mapGenerator(10,10);
	for(int i =0; i<10;i++)
	{
		for(int j =0; j<10; j++)
		{
			std::cout<<map[i][j] <<" ";
		}
		std::cout<<'\n';
	}

	return 0;
}

// ChatGPT made the following fixes:
// - Corrected the nested vector declaration in mapGenerator to create rows by cols.
// - Used std::uniform_int_distribution with gen and valid row and column bounds.
// - Fixed rootGrowing's coordinate checks to reject negative and out-of-range indices.
// - Retried duplicate seeds without decrementing an index used to access root.

// Original seed-selection code before the segmentation fault fix.
/*
	vector<vector<int>> root(islandCount,vector<int>(2,0));
	for(int i =0 ; i<islandCount; i++)
	{
		int i_x = std::uniform_int_distribution<int>(0, rows - 1)(gen);
		int i_y = std::uniform_int_distribution<int>(0, cols - 1)(gen);
		for(int j =0; j<root.size(); j++)//check if ix and iy already exist;
		{
			if(i_x == root[j][0] && i_y == root[j][1])
			{
				i--;
				break;
			}
		}
		root[i][0] = i_x;
		root[i][1] = i_y;
	}
*/
