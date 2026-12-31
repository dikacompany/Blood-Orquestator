<#
.SYNOPSIS
Checks, tests and builds Blood-Orquestator, and leaves the release archive in dist/.
.EXAMPLE
pwsh -File tools/release.ps1
#>
param([switch]$SkipTests)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
Push-Location $root
try {
    function Invoke-Blood {
        & blood @args
        if ($LASTEXITCODE -ne 0) { throw "blood $($args -join ' ') failed with code $LASTEXITCODE" }
    }

    $manifest = Get-Content 'src/app/package.blood' -Raw
    if ($manifest -notmatch 'version:\s*"([^"]+)"') { throw 'no version in src/app/package.blood' }
    $version = $Matches[1]
    # the program compares this one with GitHub to know if there is something newer.
    if (-not (Select-String -Path src/app/update.blood -SimpleMatch "const VERSION: str = `"$version`"" -Quiet)) { throw "VERSION in src/app/update.blood isn't $version" }
    if (-not (Select-String -Path CHANGELOG.md -SimpleMatch "## [$version]" -Quiet)) { throw "CHANGELOG.md has no entry for $version" }

    Invoke-Blood check
    Invoke-Blood lint
    if (-not $SkipTests) { Invoke-Blood test }

    $name = "blood-orquestator-$version-windows-x86_64"
    $dist = Join-Path $root 'dist'
    $folder = Join-Path $dist $name
    if (Test-Path $folder) { Remove-Item $folder -Recurse -Force }
    New-Item -ItemType Directory -Force $folder | Out-Null

    Invoke-Blood build orquestator.app.main -o "dist/$name/blood-orquestator.exe"
    Copy-Item LICENSE, THIRD-PARTY-NOTICES.md, CHANGELOG.md $folder
    Copy-Item licenses $folder -Recurse
    Copy-Item tools/release-readme.txt (Join-Path $folder 'README.txt')

    $zip = Join-Path $dist "$name.zip"
    if (Test-Path $zip) { Remove-Item $zip -Force }
    Compress-Archive $folder $zip
    $hash = (Get-FileHash $zip -Algorithm SHA256).Hash.ToLowerInvariant()
    # the format that sha256sum -c reads.
    [IO.File]::WriteAllText("$zip.sha256", "$hash  $name.zip`n")
    # installed programs update themselves with this file, which they look for by its name.
    $program = Join-Path $dist "$name.exe"
    Copy-Item (Join-Path $folder 'blood-orquestator.exe') $program -Force
    Write-Output "$zip"
    Write-Output "$program"
    Write-Output "sha256 $hash"
}
finally { Pop-Location }
