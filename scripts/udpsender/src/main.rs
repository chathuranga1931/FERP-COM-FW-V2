use std::net::UdpSocket;
use std::io::{self, Write};

fn main() -> std::io::Result<()> {
    // Bind to an address (localhost with no specific port since this is a client).
    let socket = UdpSocket::bind("0.0.0.0:0")?; // Use any available local port.

    // Hardcoded target IP and port.
    let target_ip = "192.168.160.36";
    let target_port = 12345;

    println!("Type messages to send to {}:{}. Type 'exit' to quit.", target_ip, target_port);

    loop {
        // Prompt the user for input.
        print!("Message: ");
        io::stdout().flush()?; // Ensure the prompt is displayed immediately.

        let mut message = String::new();
        io::stdin().read_line(&mut message)?;

        // Trim the message to remove newline characters.
        let message = message.trim();

        // Exit the loop if the user types 'exit'.
        if message == "exit" {
            break;
        }

        // Send the message to the target endpoint.
        let target = format!("{}:{}", target_ip, target_port);
        socket.send_to(message.as_bytes(), target)?;

        println!("Message sent to {}:{}", target_ip, target_port);
    }

    Ok(())
}
