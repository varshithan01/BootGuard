# BootGuard
C++17 Linux tool that checks a firmware file against a known SHA-256, models a TPM PCR extend,
reads Secure Boot and TPM state where available, and queries a Redfish-style BMC.
The BMC is simulated (`mock_bmc.py`). It is a learning project, not tested on server hardware.

## Run (Ubuntu or WSL)
    sudo apt install g++ make libssl-dev python3
    make test && make
    python3 mock_bmc.py &
    echo demo > fw.bin
    ./bootguard fw.bin $(sha256sum fw.bin | cut -d' ' -f1)
