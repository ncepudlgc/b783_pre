# Development environment for C project
FROM gcc:12

# Install development tools
RUN apt-get update && \
    apt-get install -y \
    make \
    vim \
    less \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /workspace

# Copy all project files
COPY . /workspace/

# Default to bash shell for development
CMD ["/bin/bash"]