@{
    # 8.1.1 needs NVIDIA driver 570 or later. The 8.1.2 build needs 610, which
    # GeForce GTX 900 and 10 series cards cannot install, so NVENC fails there.
    Version = '8.1.1'
    ArchiveName = 'ffmpeg-8.1.1-essentials_build.zip'
    DownloadUrl = 'https://github.com/GyanD/codexffmpeg/releases/download/8.1.1/ffmpeg-8.1.1-essentials_build.zip'
    FallbackDownloadUrls = @('https://www.gyan.dev/ffmpeg/builds/packages/ffmpeg-8.1.1-essentials_build.zip')
    ArchiveSha256 = '6F58CE889F59C311410F7D2B18895B33C03456463486F3B1EBC93D97A0F54541'
    Files = @{
        'ffmpeg.exe' = '228D7A8556258DE907FDB55F36850078EBC7680B84EC30D84EA02E99BEC1D1EB'
        'LICENSE.txt' = '8CEB4B9EE5ADEDDE47B31E975C1D90C73AD27B6B165A1DCD80C7C545EB65B903'
        'README.txt' = 'AF90CCD9D705C74CADB9C36918664353DE0533EADE19F7CCD5CBE6081C262001'
    }
}
