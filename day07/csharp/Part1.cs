
string filePath = args[0];

var input = ParseInputFile(filePath);

Console.WriteLine(InterpretLine(input,"SHOVEL"));




Coordinate InterpretLine(Dictionary<string, LineOrCoordinate[]> input, string identifier)
{
    var instructions = input[identifier];

    foreach (var item in instructions)
    {
        if (item is Coordinate coord)
        {
            if (instructions.Length > 1)
                input[identifier] = [coord];
            return coord;
        }

        if (item is not string line)
            throw new Exception("Invalid input");

        
        if (line.StartsWith("is between"))
        {
            var split = line[("is between".Length + 1)..].Split(" and ",
                StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);
            var pointA = InterpretLine(input, split[0]);
            var pointB = InterpretLine(input, split[1]);

            var pos = new Coordinate((pointA.X + pointB.X) / 2, (pointA.Y + pointB.Y) / 2);
            input[identifier] = [pos];
            return pos;
        }
        else if (line.StartsWith("is at"))
        {
            var split = line[("is at".Length + 1)..]
                .Split(",", StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);
            var pos = new Coordinate(int.Parse(split[0]), int.Parse(split[1]));
            input[identifier] = [pos];
            return pos;
        }
        else
        {
            var split = line[("is".Length + 1)..].Split([",", "from"],
                StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);

            int xDiff = int.Parse(split[0]);
            int yDiff = int.Parse(split[1]);
            var point = InterpretLine(input, split[2]);

            var pos = new Coordinate(point.X + xDiff, point.Y + yDiff);
            input[identifier] = [pos];
            return pos;
        }
    }

    throw new Exception("wht");
}

Dictionary<string, LineOrCoordinate[]> ParseInputFile(string filePath)
{
    return File.ReadLines(filePath)
        .Select(t=> (t[..(t.IndexOf(' '))],t[(t.IndexOf(' ')+1)..]))
        .GroupBy(t=> t.Item1, t=> (LineOrCoordinate) t.Item2)
        .ToDictionary(t=> t.Key, t=> t.ToArray());
}

union LineOrCoordinate(string, Coordinate);
record Coordinate(int X, int Y);