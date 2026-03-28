FROM ghcr.io/userver-framework/ubuntu-22.04-userver-pg:latest

WORKDIR /EPIC_System

COPY . .

RUN cmake -B build -S . && cmake --build build --parallel

EXPOSE 8080

CMD ["./build/EPIC_System", "--config", "/EPIC_System/configs/static_config.yaml"]
