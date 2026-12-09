param([string]$Source = "$env:USERPROFILE\OneDrive\Documents\Arduino\AWS_TLS_secure\AWS_TLS_secure.ino")
$ErrorActionPreference = "Stop"
$sourceText = Get-Content -LiteralPath $Source -Raw
$names = [ordered]@{ssid="WIFI_NAME";password="WIFI_PASS";mqtt_server="AWS_HOST";clientID="DEVICE_ID";AWS_ROOT_CA="ROOT_CA";AWS_DEVICE_CERT="DEVICE_CERT";AWS_PRIVATE_KEY="DEVICE_KEY"}
$header = @("#pragma once")
foreach ($pair in $names.GetEnumerator()) {
    $pattern = '(?ms)^\s*(?:static\s+)?const\s+char\s*\*?\s*' + $pair.Key + '\s*(?:\[\])?\s*(?:PROGMEM\s*)?=\s*(?<literal>R"(?<delimiter>\w*)\(.*?\)\k<delimiter>"|"(?:\\.|[^"\\])*")\s*;'
    $match = [regex]::Match($sourceText,$pattern)
    if (!$match.Success) {throw "Missing declaration for $($pair.Key). The existing header was preserved."}
    $header += "static const char $($pair.Value)[] = " + $match.Groups["literal"].Value + ";"
}
[IO.File]::WriteAllText((Join-Path $PSScriptRoot "WeatherStation\station_config.h"),($header -join [Environment]::NewLine))
Write-Host "Configured from your existing sketch."