const string filePath = "input.txt";
var aa = File.ReadAllLines(filePath)
    .GroupBy(x => x)
    .OrderByDescending(t => t.Count())
    .Take(3)
    .ToArray();
var top = aa    
    .Select(t => long.Parse(t.Key))
    .ToArray();

foreach (var l in aa)
{
    Console.WriteLine($"{l.Key}: {l.Count()}");
}

var solution = top.Aggregate(1L, (a, b) => a * b);
    
Console.WriteLine(solution);