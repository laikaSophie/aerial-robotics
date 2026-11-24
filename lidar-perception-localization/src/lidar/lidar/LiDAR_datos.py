import rclpy
from rclpy.node import Node
from sensor_msgs.msg import LaserScan
import csv
import time
import os


class MiSuscriptorLidar(Node):

    def __init__(self):
        super().__init__('mi_nodo_suscriptor')

        self.subscription = self.create_subscription(
            LaserScan,
            '/scan',
            self.procesar_lectura,
            10
        )

        ruta_escritorio = os.path.join('/home/sanas', 'Escritorio')

        self.archivo_csv = open(
            os.path.join(ruta_escritorio, 'datos_lidar.csv'),
            'w',
            newline=''
        )

        self.writer = csv.writer(self.archivo_csv)
        self.writer.writerow(['timestamp', 'distancias'])

        self.primer_mensaje_recibido = False
        self.ultima_conexion = time.time()

        self.timer_vigilante = self.create_timer(
            1.0,
            self.verificar_conexion
        )

        self.get_logger().info(
            'Suscriptor listo y escuchando el canal /scan...'
        )


    def procesar_lectura(self, msg):

        self.primer_mensaje_recibido = True
        self.ultima_conexion = time.time()

        timestamp = self.get_clock().now().nanoseconds

        distancias = msg.ranges
        total_puntos = len(distancias)

        self.writer.writerow(
            [timestamp, list(distancias)]
        )

        self.get_logger().info(
            f'Recibidos {total_puntos} puntos.'
        )

        ruta_log = os.path.join(
            '/home/sanas',
            'Escritorio',
            'log_lidar.txt'
        )

        with open(ruta_log, 'a') as f:
            f.write(f'{list(distancias)}\n')


    def verificar_conexion(self):

        if not self.primer_mensaje_recibido:
            return

        if time.time() - self.ultima_conexion > 4.0:
            self.get_logger().warning(
                'Sin datos del LiDAR, esperando reconexion...'
            )


    def destroy_node(self):

        self.archivo_csv.close()
        super().destroy_node()



def main(args=None):

    rclpy.init(args=args)

    nodo = MiSuscriptorLidar()

    try:
        rclpy.spin(nodo)

    except KeyboardInterrupt:
        print("Cierre detectado, saliendo...")

    finally:
        nodo.destroy_node()

        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()