;

(function($){
	$.getScript('http://local.csdn.net:8089/socket.io/socket.io.js', function () {
		var socket = io.connect(~location.host.indexOf('local.csdn.net') ?
			'http://local.csdn.net:8089' :
			'http://notice.csdn.net' );
		socket.on('connect', function () {
			
		});
	});

	// $.getScript('http://notice.csdn.net:8088/socket.io/socket.io.js', function () {
	// 	var socket = eio(~location.host.indexOf('local.csdn.net') ?
	// 		'http://local.csdn.net:8088' :
	// 		'http://notice.csdn.net:8088' );
	// 	socket.on('connect', function () {
			
	// 	})
	// });
}(jQuery));
