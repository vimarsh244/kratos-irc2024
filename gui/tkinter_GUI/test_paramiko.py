import paramiko
import sys
import tty
import termios

def wait_for_q():
    print("Press 'q' to close the SSH connection...")
    fd = sys.stdin.fileno()
    old_settings = termios.tcgetattr(fd)
    try:
        tty.setraw(sys.stdin.fileno())
        while True:
            if sys.stdin.read(1) == 'q':
                break
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)

def send_command_to_rover():
    # SSH connection details
    hostname = "192.168.1.10"
    username = "kratos"
    password = "kratos123"

    # Connect to the rover
    ssh_client = paramiko.SSHClient()
    ssh_client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    ssh_client.connect(hostname, username=username, password=password)

    # Command to send to the rover
    command = 'rqt_graph'

    # Execute the command
    stdin, stdout, stderr = ssh_client.exec_command(command)

    # Print the output (if any)
    print(stdout.read().decode())

    # Wait for 'q' key press
    wait_for_q()

    # Close the SSH connection
    ssh_client.close()

if __name__ == "__main__":
    send_command_to_rover()
