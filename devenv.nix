{
  pkgs,
  ...
}:

let
  sdccPackage = pkgs.sdcc;
in
{
  env = {
    STC_PORT = "/dev/ttyUSB0";
    STC_BAUD = "4800";
    STCGAL_OPTS = "-P stc89a";
    MONITOR_BAUD = "10375";
    SDCC = "${sdccPackage}/bin/sdcc";
    PACKIHX = "${sdccPackage}/bin/packihx";
    MAKEBIN = "${sdccPackage}/bin/makebin";
    UV_PYTHON = "${pkgs.python3}/bin/python";
    UV_PYTHON_DOWNLOADS = "never";
  };

  packages = [
    pkgs.go-task
    pkgs.libusb1
    pkgs.minicom
    pkgs.picocom
    pkgs.pkg-config
    pkgs.prettier
    pkgs.python3
    pkgs.srecord
    sdccPackage
    pkgs.usbutils
    pkgs.uv
  ];

  languages.c.enable = true;
  languages.python = {
    enable = true;
    uv = {
      enable = true;
      sync.enable = true;
    };
  };
}
