// group members : long, ming, hamza
//
// Coding by long
//
// Intuitive solution
#include<vector>
using std::vector;
#include<limits>
#include<iostream>
#include<fstream>// library for writing to file
#include <random>
#include <cmath>
#include<stack>
#include<chrono>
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
	
	if (x < 0 || y < 0 || x >= grid.size() || y >= grid[x].size() ||
	    searched[x][y] || grid[x][y] != 1)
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
vector<int> InfoOfIsland(vector<vector<int>>& grid)
{
	size_t colsize = grid.size();
	size_t rowsize = grid[0].size();
	vector<vector<bool>> searched(colsize,vector<bool>(rowsize,false))   ; 
	std::stack<int> islandSize;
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
				islandSize.push(countIsland(searched,grid,i,j));
			}
		}
	}
	vector<int> result(islandSize.size());
	for(int i =0; i< result.size();i++)
	{
		result[i] = islandSize.top();
		islandSize.pop();
	}
	return result;
}
int traceIsland(vector<vector<bool>>& searched, vector<vector<int>>& grid, size_t x, size_t y)
{
	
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
	double mean = rows; // u = rows/2
	double variance = 3; // if size of the matrix is 10x10, then mean = size of a row, and variance =3, not a bad case for now3, not a bad case for now3, not a bad case for now
	//defining distribution
	std::normal_distribution<double> dist(mean,variance);
	//generating random number of islands(how many root will be generated)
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
		rootGrowing(x,y,map,gen,0.6);// p =0.8
	}
}
//using dfs with probability(bernoulli) to determine if x and y should be island or water
void rootGrowing(int x, int y, vector<vector<int>>& map,std::mt19937& gen, double p)// 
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
	std::uniform_real_distribution<double> dist1(0.1,0.2);// p will minus a random number between 0.1 and 0.2
	rootGrowing(x+1,y,map,gen,p-dist1(gen));
	rootGrowing(x-1,y,map,gen,p-dist1(gen));
	rootGrowing(x,y+1,map,gen,p-dist1(gen));
	rootGrowing(x,y-1,map,gen,p-dist1(gen));
}
void testingGeneratorLab(size_t x,size_t n, size_t m )
{
	std::ofstream labresult("area.txt");
	std::ofstream labresult2("islandcount.txt");
	if (!labresult) {
        std::cerr << "Could not open output.txt\n";
        return ;
    }

	for(int i =0; i<x;i++)
	{
		vector<vector<int>> map = mapGenerator(n,m);
		vector<int> islandInfo = InfoOfIsland(map);
		// std::cout<<"map"<<i+1<<" : number of islands = "<<islandInfo.size() <<'\n';
		labresult2<<islandInfo.size()<<'\n';
		for(int j =0; j<islandInfo.size(); j++)
		{
			labresult<< islandInfo[j] << " ";
		}
		labresult<<'\n';
		for(int j =0; j<n;j++)
		{
			for(int k =0; k<m; k++)
			{
				std::cout<<map[j][k] <<" ";
			}
			std::cout<<'\n';
		}
		std::cout<<"\n===========\n";

	}
}
void timeMeasureLab(int increasing_rate,int max)
{
	std::ofstream labresult("time.txt");
	if (!labresult) {
		std::cerr << "Could not open output.txt\n";	
	}
	int n = 100;
	while(n<=max)
	{
		vector<vector<int>> map = mapGenerator(n,n);
		auto start = std::chrono::high_resolution_clock::now();
		int maxArea = maxAreaOfIsland(map);
		auto end = std::chrono::high_resolution_clock::now();
		std::chrono::duration<double> elapsed = end - start;
		labresult<<n<<" "<<elapsed.count()<<"\n";
		n+=increasing_rate;
	}

}
int main()
{
	// vector<vector<int>> map = mapGenerator(10,10);
	// for(int i =0; i<10;i++)
	// {
	// 	for(int j =0; j<10; j++)
	// 	{
	// 		std::cout<<map[i][j] <<" ";
	// 	}
	// 	std::cout<<'\n';
	// }
	// testingGeneratorLab(100,10,10);
	// timeMeasureLab(100,10000);
vector<vector<int>> grid = {
    {0, 0, 0, 0, 0},
    {0, 1, 1, 0, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 1, 0},
    {0, 0, 0, 0, 0}
};	

maxAreaOfIsland(grid);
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
