

string filePath = args[0];

Operation[] operations = [.. ParseOperations(filePath)];


var first = new Node()
{
    Value = 0
};

HashSet<Node> AllNodes = [];
var queue = new Queue<Node>();
queue.Enqueue(first);


while (queue.TryDequeue(out var node))
{
    node.Visited = true;
    // if (AllNodes.TryGetValue(node, out _))
    //     throw new Exception("node already visited!");
    // AllNodes.Add(node);

    foreach (var op in operations)
    {
        var nextValue = Execute(op, node.Value);
        var nextNode = new Node() { Value = nextValue };

        if (AllNodes.TryGetValue(nextNode, out var existingNode))
        {
            node.Edges.Add(new Edge()
            {
                NextNode = existingNode,
                op = op
            });
            continue;
        }
        
        AllNodes.Add(nextNode);
        node.Edges.Add(new Edge()
        {
            NextNode = nextNode,
            op = op
        });
        queue.Enqueue(nextNode);
    }
}


long total = AllNodes.Aggregate(0, (a, b) => a + b.Value);

Console.WriteLine(total);




int Execute(Operation op, int value)
{
    int nextValue;
    switch (op)
    {
        case AppendOperation appendOperation:
            nextValue = value * 10 + appendOperation.Number;
            break;
        case BackspaceOperation backspaceOperation:
            nextValue = value / 10;
            break;
        case DivideOperation divideOperation:
            nextValue = value / divideOperation.Number;
            break;
        case MultiplyOperation multiplyOperation:
            nextValue = value * multiplyOperation.Number;
            break;
        case OctoOperation octoOperation:
            var tt = Convert.ToString(value, 8);
            nextValue = int.Parse(tt);
            break;
        case ReplaceOperation replaceOperation:
            var t = value.ToString().Replace(replaceOperation.Source, replaceOperation.Dest);
            nextValue = int.Parse(t);
            break;
        default:
            throw new ArgumentOutOfRangeException(nameof(op));
    }

    if (nextValue / 10000 > 0)
        nextValue = value;

    return nextValue;
}

IEnumerable<Operation> ParseOperations(string filename)
{
    var text = File.ReadAllText(filePath)
        .Split(' ', StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries)
        .Select(part => part.Trim('[', ']'));

    foreach (var part in text)
    {
        if (part[0] is '*')
            yield return new MultiplyOperation(int.Parse(part[1..]));
        else if (part[0] is '/')
            yield return new DivideOperation(int.Parse(part[1..]));
        else if (part.Equals("oct", StringComparison.OrdinalIgnoreCase))
            yield return new OctoOperation();
        else if (part.Equals("bksp", StringComparison.OrdinalIgnoreCase))
            yield return new BackspaceOperation();
        else if (part.Contains("->"))
            yield return new ReplaceOperation(part[0], part[^1]);
        else
            yield return new AppendOperation(int.Parse(part));
    }
}

closed record Operation;

record AppendOperation(int Number) : Operation;

record ReplaceOperation(char Source, char Dest) : Operation;

record MultiplyOperation(int Number) : Operation;

record DivideOperation(int Number) : Operation;

record BackspaceOperation : Operation;

record OctoOperation : Operation;

class Edge
{
    public required Operation op { get; set; }
    public required Node NextNode { get; set; }
}

class Node : IEquatable<Node>
{
    public bool Visited { get; set; }= false;
    public required int  Value { get; set; }
    public List<Edge> Edges { get; set; }= [];

    public bool Equals(Node? other)
    {
        if (other is null) return false;
        if (ReferenceEquals(this, other)) return true;
        return Value == other.Value;
    }

    public override bool Equals(object? obj)
    {
        if (obj is null) return false;
        if (ReferenceEquals(this, obj)) return true;
        if (obj.GetType() != GetType()) return false;
        return Equals((Node)obj);
    }

    public override int GetHashCode()
    {
        return Value;
    }
}