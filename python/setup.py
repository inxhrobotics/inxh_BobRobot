from setuptools import setup, find_packages
import os

this_directory = os.path.abspath(os.path.dirname(__file__))
readme_path = os.path.join(this_directory, "README.md")
long_description = ""
if os.path.exists(readme_path):
    with open(readme_path, encoding="utf-8") as f:
        long_description = f.read()

setup(
    name="inxhrobotics-bob",
    version="2.0.0",
    description="Python AI & Computer Vision Library for INXH Robotics Bob Biped Robot Kit (v2.0)",
    long_description=long_description,
    long_description_content_type="text/markdown",
    author="INXH Robotics",
    author_email="info@inxhrobotics.com",
    url="https://github.com/inxhrobotics/inxh_BobRobot",
    packages=find_packages(),
    install_requires=[
        "opencv-python>=4.5.0",
        "mediapipe>=0.8.9",
        "pyserial>=3.5"
    ],
    classifiers=[
        "Programming Language :: Python :: 3",
        "License :: OSI Approved :: MIT License",
        "Operating System :: OS Independent",
    ],
    python_requires=">=3.7",
)
