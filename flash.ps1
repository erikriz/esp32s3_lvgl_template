[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [ValidatePattern('^COM[0-9]+$')]
    [string]$Port,
    [string]$Python = 'python',
    [switch]$UseBuild
)

$ErrorActionPreference = 'Stop'
if ($UseBuild) {
    $bootloader = Join-Path $PSScriptRoot 'build\bootloader\bootloader.bin'
    $partitions = Join-Path $PSScriptRoot 'build\partition_table\partition-table.bin'
    $application = Join-Path $PSScriptRoot 'build\esp32s3_lvgl_template.bin'
} else {
    $bootloader = Join-Path $PSScriptRoot 'firmware\bootloader.bin'
    $partitions = Join-Path $PSScriptRoot 'firmware\partition-table.bin'
    $application = Join-Path $PSScriptRoot 'firmware\esp32s3_lvgl_template.bin'
}
foreach ($binary in @($bootloader, $partitions, $application)) {
    if (-not (Test-Path -LiteralPath $binary -PathType Leaf)) {
        throw "No se encontro el binario: $binary"
    }
}

& $Python -m esptool --chip esp32s3 --port $Port --baud 460800 `
    --before default_reset --after hard_reset write_flash `
    --flash_mode dio --flash_freq 80m --flash_size 16MB `
    0x0 $bootloader 0x8000 $partitions 0x10000 $application
if ($LASTEXITCODE -ne 0) {
    throw "La carga fallo (codigo $LASTEXITCODE). Revisar puerto, cable y BOOT/RESET."
}
