islandCounts = sscanf(fileread('islandcount.txt'), '%d');  % One count per map
islandAreas  = sscanf(fileread('area.txt'), '%d');   % One area per island


figure;

subplot(2, 1, 1);
areaEdges = (min(islandAreas) - 0.5):1:(max(islandAreas) + 0.5);
histogram(islandAreas, 'BinEdges', areaEdges);
xticks(min(islandAreas):max(islandAreas));
xlabel('Island area (grid cells)');
ylabel('Number of islands');
title('Distribution of Island Areas');
grid on;

subplot(2, 1, 2);
countEdges = -0.5:1:(max(islandCounts) + 0.5);
histogram(islandCounts, 'BinEdges', countEdges);
xticks(0:max(islandCounts));
xlabel('Number of islands per map');
ylabel('Number of maps');
title('Distribution of Island Counts');
grid on;

%======
data = readmatrix('time.txt');
n = data(:, 1);
elapsedSeconds = data(:, 2);

% Fit t = a*n^2 + b.
p = polyfit(n.^2, elapsedSeconds, 1);
nFit = linspace(min(n), max(n), 200);
tFit = polyval(p, nFit.^2);

figure;
scatter(n, elapsedSeconds, 40, 'b', 'filled');
hold on;
plot(nFit, tFit, 'r--', 'LineWidth', 1.5);
hold off;

xlabel('Map side length n');
ylabel('Elapsed time (seconds)');
legend('Measured times', 'Quadratic fit', 'Location', 'best');
title('Square Map with length size n Vs. Runtime for Max Area of Island');
grid on;
