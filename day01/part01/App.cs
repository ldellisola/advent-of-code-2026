const string filePath = "input.txt";
var top = File.ReadAllLines(filePath)
    .GroupBy(x => x)
    .OrderByDescending(t => t.Count())
    .Take(3)
    .Select(t => long.Parse(t.Key));

var solution = top.Aggregate(1L, (a, b) => a * b);
    
Console.WriteLine(solution);