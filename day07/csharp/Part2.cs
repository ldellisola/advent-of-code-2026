#:package MathNet.Numerics@5.0.0


using MathNet.Numerics.LinearAlgebra;
using MathNet.Numerics.LinearAlgebra.Double;

string filePath = args[0];


var rules = ParseInputFile(filePath);
var variables = rules.SelectMany<Rule,string>(t => t switch
    {
        ExactLocationRule r => [r.Identifier],
        OffsetRule r => [r.Identifier, r.A],
        BetweenRule r => [r.Identifier, r.A, r.B]
    })
    .Distinct(StringComparer.OrdinalIgnoreCase)
    .Order(StringComparer.OrdinalIgnoreCase)
    .ToArray();

// variables
int variableLength = variables.Length;

// rules
int ruleLength = rules.Length;

Matrix<double> A = new DenseMatrix(ruleLength, variableLength);
Matrix<double> Cx = new DenseMatrix(ruleLength,1);
Matrix<double> Cy = new DenseMatrix(ruleLength,1);
foreach (var (i, rule) in rules.Index()) 
{
    // a[rule,variable]

    switch (rule)
    {
        //  Identifier = {x,y}
        case ExactLocationRule r:
        {
            int varIndex = variables.IndexOf(r.Identifier);
            A[i, varIndex] = 1;
            Cx[i,0] = r.Location.X;            
            Cy[i,0] = r.Location.Y;
            break;
        }
        // Identifier - A = {x,y)
        case OffsetRule r:
        {
            int identifierVarIndex = variables.IndexOf(r.Identifier);
            int aVarIndex = variables.IndexOf(r.A);
            A[i, identifierVarIndex] = 1;
            A[i, aVarIndex] = -1;
            Cx[i,0] = r.Offset.X;
            Cy[i,0] = r.Offset.Y;
            break;
        }
        
        // Identifier * 2 - B - A = 0
        case BetweenRule r:
        {
            int identifierVarIndex = variables.IndexOf(r.Identifier);
            int aVarIndex = variables.IndexOf(r.A);
            int bVarIndex = variables.IndexOf(r.B);
            A[i, identifierVarIndex] = 2;
            A[i, aVarIndex] = -1;
            A[i, bVarIndex] = -1;
            Cx[i,0] = 0;
            Cy[i,0] = 0;
            break;
        }
    }
}


var x = A.PseudoInverse() * Cx;

var y = A.PseudoInverse() * Cy;

var wantedIndex = variables.IndexOf("X");

Console.WriteLine($"{x[wantedIndex,0]}, {y[wantedIndex,0]}");



Rule[] ParseInputFile(string filePath)
{
    return
    [
        .. File.ReadLines(filePath)
            .Select(ParseRule)
    ];
}


static Rule ParseRule(string line)
{
    var ss = line.Split(' ', 2,StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);

    var identifier = ss[0];
    line = ss[1];
    
    if (line.StartsWith("is between"))
    {
        var split = line[("is between".Length + 1)..].Split(" and ",
            StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);
        var pointA = split[0];
        var pointB = split[1];
        return new BetweenRule(identifier,pointA, pointB);
    }
    else if (line.StartsWith("is at"))
    {
        var split = line[("is at".Length + 1)..]
            .Split(",", StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);
        var pos = new Coordinate(int.Parse(split[0]), int.Parse(split[1]));
        return new ExactLocationRule(identifier,pos);
    }
    else
    {
        var split = line[("is".Length + 1)..].Split([",", "from"],
            StringSplitOptions.RemoveEmptyEntries | StringSplitOptions.TrimEntries);

        int xDiff = int.Parse(split[0]);
        int yDiff = int.Parse(split[1]);

        return new OffsetRule(identifier,new Coordinate(xDiff, yDiff), split[2]);
    }
}


record Coordinate(int X, int Y);


closed record Rule(string Identifier);


//  Identifier = {x,y}
record ExactLocationRule(string Identifier, Coordinate Location) : Rule(Identifier);

// Identifier  = (A + B) /2
// Identifier * 2 = (A + B)
// A = Identifier * 2 - B
record BetweenRule(string Identifier, string A, string B) : Rule(Identifier);

// Identifier = A + {x,y}
// Identifier - A = {x,y)
record OffsetRule(string Identifier, Coordinate Offset, string A) : Rule(Identifier);