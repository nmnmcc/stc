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
    STC_BAUD = "115200";
    MONITOR_BAUD = "9600";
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
