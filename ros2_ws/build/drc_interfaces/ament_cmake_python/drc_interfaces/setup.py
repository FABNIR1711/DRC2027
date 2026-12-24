from setuptools import find_packages
from setuptools import setup

setup(
    name='drc_interfaces',
    version='0.0.1',
    packages=find_packages(
        include=('drc_interfaces', 'drc_interfaces.*')),
)
