<#
PowerShell helper to download required models and cascade files.
Run from the `0bject_detection` folder in PowerShell:
    .\download_models.ps1
#>

$files = @(
    @{ url = 'https://raw.githubusercontent.com/opencv/opencv/master/data/haarcascades/haarcascade_frontalface_default.xml'; out = 'haarcascade_frontalface_default.xml' },
    @{ url = 'https://raw.githubusercontent.com/opencv/opencv/master/data/haarcascades/haarcascade_eye.xml'; out = 'haarcascade_eye.xml' },
    @{ url = 'https://raw.githubusercontent.com/chuanqi305/MobileNet-SSD/master/MobileNetSSD_deploy.prototxt'; out = 'MobileNetSSD_deploy.prototxt' },
    @{ url = 'https://github.com/chuanqi305/MobileNet-SSD/raw/master/MobileNetSSD_deploy.caffemodel'; out = 'MobileNetSSD_deploy.caffemodel' }
)

foreach ($f in $files) {
    if (-not (Test-Path $f.out)) {
        Write-Host "Downloading $($f.out)..."
        try {
            Invoke-WebRequest -Uri $f.url -OutFile $f.out -UseBasicParsing -ErrorAction Stop
            Write-Host "Saved $($f.out)"
        } catch {
            Write-Warning "Failed to download $($f.url): $_"
        }
    } else {
        Write-Host "$($f.out) already exists, skipping."
    }
}
