use std::net::UdpSocket;
use std::str;

fn main() -> std::io::Result<()> {
    // Bind the UDP socket to the desired address and port.
    let socket = UdpSocket::bind("0.0.0.0:12345")?;
    println!("UDP server started on port 12345.");

    let mut buffer = [0; 1024]; // Buffer to hold incoming data.

    loop {
        // Receive data from any client.
        let (bytes_received, src) = socket.recv_from(&mut buffer)?;

        // Log the sender information and data to the console.
        println!("Received data from {}: ", src);

        // Convert the received bytes into a string, if possible.
        if let Ok(message) = str::from_utf8(&buffer[..bytes_received]) {
            println!("Data: {}", message);
        } else {
            println!("Received non-UTF-8 data.");
        }
    }
}