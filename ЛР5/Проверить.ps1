$demo = Join-Path ([IO.Path]::GetTempPath()) ('lab05-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $demo | Out-Null
$text = Join-Path $demo 'input.txt'
$book = Join-Path $demo 'book.txt'
$coded = Join-Path $demo 'encoded.bin'
$decoded = Join-Path $demo 'decoded.txt'
[IO.File]::WriteAllText($text, ("Hello, ASCII!`nA sample line for file testing.`n" * 800), [Text.Encoding]::ASCII)
[IO.File]::WriteAllText($book, 'alpha, beta; num9', [Text.Encoding]::ASCII)
'n','p','q' | & (Join-Path $PSScriptRoot 'lab5.exe') $text $book $coded $decoded
if ($LASTEXITCODE -ne 0) { throw 'Lab 5 failed' }
if ((Get-FileHash -LiteralPath $text).Hash -ne (Get-FileHash -LiteralPath $decoded).Hash) {
    throw 'Decoded file differs from the original'
}
Write-Output "Original and decoded files match. Demo files: $demo"

