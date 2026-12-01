param(
    [Parameter(Mandatory=$true)]
    [int]$Year,

    [Parameter(Mandatory=$true)]
    [int]$Day
)

Set-Location $PSScriptRoot

$DayFormatted = "{0:D2}" -f $Day
$Dir = "$Year/day$DayFormatted"

# Create directory
New-Item -ItemType Directory -Force -Path $Dir | Out-Null

# Copy C++ templates
foreach ($File in @("part1.cpp", "part2.cpp")) {
    if (!(Test-Path "$Dir/$File")) {
        Copy-Item "template.cpp" "$Dir/$File"
    }
}

# Copy Makefile
if (!(Test-Path "$Dir/Makefile")) {
    Copy-Item "Makefile" "$Dir/Makefile"
}

# Create input files
foreach ($File in @("input.txt", "example.txt")) {
    if (!(Test-Path "$Dir/$File")) {
        New-Item -ItemType File -Path "$Dir/$File" | Out-Null
    }
}

Write-Host "Created $Dir"