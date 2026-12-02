#!/usr/bin/env dotnet

var program = File.ReadAllText("./input.txt").ToCharArray();

char[] pattern = ['r','o','y','g','b','v'];

List<char> newProgram = [];
Dictionary<char, int> waypoints = program
    .GroupBy(t => t)
    .ToDictionary(t => t.Key, t => t.Count());

var first = 'r';
newProgram.AddRange(Enumerable.Repeat(first,waypoints[first]));
var second = GetFurthestWaypoint(first);
if (waypoints.TryGetValue(second, out var secondValue))
{
    newProgram.AddRange(Enumerable.Repeat(second,secondValue));
}
var third = GetFurthestWaypoint(second);
if (waypoints.TryGetValue(third, out var thirdValue))
{
    newProgram.AddRange(Enumerable.Repeat(third,thirdValue));
}
var fourth = GetFurthestWaypoint(third);
if (waypoints.TryGetValue(fourth, out var fourthValue))
{
    newProgram.AddRange(Enumerable.Repeat(fourth,fourthValue));
}
var fifth = GetFurthestWaypoint(fourth);
if (waypoints.TryGetValue(fifth, out var fifthValue))
{
    newProgram.AddRange(Enumerable.Repeat(fifth,fifthValue));
}
var sixth = GetFurthestWaypoint(fifth);
if (waypoints.TryGetValue(sixth, out var sixthValue))
{
    newProgram.AddRange(Enumerable.Repeat(sixth,sixthValue));
}



char GetFurthestWaypoint(char current)
{
    var ic = pattern.IndexOf(current);
    var next = (pattern.Length + ic - 1) % pattern.Length;
    return pattern[next];
}






int i = 0;
foreach (var c in newProgram)
{
    while (c != pattern[++i % pattern.Length])
    {
    }
}

Console.WriteLine(i);
