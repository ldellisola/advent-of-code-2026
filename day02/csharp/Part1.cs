#!/usr/bin/env dotnet

var program = File.ReadAllText("./input.txt").ToCharArray();

char[] pattern = ['r','o','y','g','b','v'];

int i = 0;
foreach (var c in program)
{
    while (c != pattern[++i % pattern.Length])
    {
    }
}

Console.WriteLine(i);