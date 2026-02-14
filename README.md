# File Storage REST API

A high-performance file storage REST API built with C++ and the Crow web framework.

## Features

- 📤 Upload files via POST request
- 📥 Download files via GET request
- 🗑️ Delete files via DELETE request
- 📋 List all stored files
- ⚡ Built with C++17 for maximum performance

## API Endpoints

| Method | Endpoint | Description |
|--------|----------|-------------|
| GET | `/health` | Health check |
| POST | `/upload/<filename>` | Upload a file |
| GET | `/download/<filename>` | Download a file |
| DELETE | `/delete/<filename>` | Delete a file |
| GET | `/files` | List all files |

## Technologies Used

- **C++17**
- **Crow** - Fast C++ web framework
- **CMake** - Build system
- **Boost** - C++ libraries

## Building and Running

### Prerequisites
- C++17 compiler (GCC/Clang)
- CMake 3.10+
- Boost libraries
- OpenSSL

### Build Instructions
```bash
mkdir build && cd build
cmake ..
cmake --build .
./file_storage_api
```

The server will start on `http://localhost:8080`

## Example Usage
```bash
# Upload a file
curl -X POST http://localhost:8080/upload/test.txt -d "Hello World"

# List all files
curl http://localhost:8080/files

# Download a file
curl http://localhost:8080/download/test.txt

# Delete a file
curl -X DELETE http://localhost:8080/delete/test.txt
```

## Deployment

Deployed on AWS EC2 (coming soon)

## Author

[reekk05](https://github.com/reekk05)
