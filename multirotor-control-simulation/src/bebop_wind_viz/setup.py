from setuptools import find_packages, setup

package_name = 'bebop_wind_viz'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
         ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='chris',
    maintainer_email='chris@todo.todo',
    description='Visualizacion de particulas de viento para Bebop',
    license='Apache-2.0',
    entry_points={
        'console_scripts': [
            'wind_particles = bebop_wind_viz.wind_particles:main',
            'bebop_model = bebop_wind_viz.bebop_model:main',
            'trajectory_viz = bebop_wind_viz.trajectory_viz:main',
        ],
    },
)
