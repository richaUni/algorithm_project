




int max(int a, int b)
{
	if(a>b)
	{
		return a;
	}
	return b;
}// or return (a>b)?a:b
int maxAreaOfIsland(vector<vector<int>>& grid)
{
	size_t num_of_rows = grid.size();//or coloumn size
	size_t rowsize = grid[0].size();
	int maxArea = 0 ;
	vector<vector<bool>> searched(num_of_rows,vector<bool>(rowsize,false));
	for(size_t i =0; i<num_of_rows; i++)
	{
		for(size_t j =0; j<rowsize; j++)
		{
			if(grid[i][j]==1)		
			{
				maxArea = max(maxArea,countArea(i,j,grid,searched));//where max returns the maximum val
			}
		}
	}
	return maxArea;
}
int countArea(size_t i, size_t j,vector<vector<int>>& grid,vector<vector<bool>>& searched )
{
	//define of this function in simpler case : count current area -> 1, and area in four directions   
	// 1. check if current position is out of bound -> return 0
	// 2. check if current position is water(0) ->return 0
	// 3.*check if current postion is already seeked(counted)s
	if(i< 0 || j< 0 || i >= grid.size() || j >= grid[0].size() || grid[i][j] == 0|| searched[i][j])
	{
		return 0;
	}
	int count = 1;
	searched[i][j]= true;
	count+=countArea(i,j+1,grid,searched);// right
	count+=countArea(i-1,j,grid,searched);//down
	count+=countArea(i,j-1,grid,searched);//left
	count+=countArea(i+1,j,grid,searched);//up
	return count;
}
