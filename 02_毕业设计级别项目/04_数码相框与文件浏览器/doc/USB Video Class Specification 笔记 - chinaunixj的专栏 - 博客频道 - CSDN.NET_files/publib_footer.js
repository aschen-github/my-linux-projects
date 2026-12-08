document.write("<link rel='stylesheet' type='text/css' href='http://csdnimg.cn/pubfooter/css/pub_footer_2012.css' />");
document.write("<div id='pub_footerall' class='pub_footerall'>");
document.write("<dl>");
document.write("<dt></dt>");
document.write(" <dd><a href='http://www.csdn.net/company/about.html' target='_blank'>公司简介</a>|<a href='http://www.csdn.net/company/recruit.html' target='_blank'>招贤纳士</a>|<a href='http://www.csdn.net/company/marketing.html' target='_blank'>广告服务</a>|<a href='http://www.csdn.net/company/account.html' target='_blank'>银行汇款帐号</a>|<a href='http://www.csdn.net/company/contact.html' target='_blank'>联系方式</a>|<a href='http://www.csdn.net/company/statement.html' target='_blank'>版权声明</a>|<a href='http://www.csdn.net/company/layer.html' target='_blank'>法律顾问</a>|<a href='mailto:webmaster@csdn.net'>问题报告</a></dd>");
document.write( "<dd><a href='http://wpa.qq.com/msgrd?v=3&uin=2355263776&site=qq&menu=yes' target='_blank' class='qq'>QQ客服</a> <a href='http://e.weibo.com/csdnsupport/profile' target='_blank' class='weibo'>微博客服</a> <a href='http://bbs.csdn.net/forums/Service' target='_blank' class='online'>论坛反馈</a> <a href='mailto:webmaster@csdn.net' class='email'>联系邮箱：webmaster@csdn.net</a> <span class='phone'>服务热线：400-600-2320</span></dd>")
document.write("<dd>京&nbsp;ICP&nbsp;证&nbsp;070598&nbsp;号</dd>");
document.write("<dd>北京创新乐知信息技术有限公司 版权所有</dd>");
document.write("<dd>世纪乐知(北京)网络技术有限公司 提供技术支持</dd>");
document.write("<dd>江苏乐知网络技术有限公司 提供商务支持</dd>");
//document.write("<dd><img src='http://csdnimg.cn/pubfooter/images/ico_email.gif' alt='' title='' /> 联系邮箱：webmaster(at)csdn.net</dd>");
document.write("<dd>Copyright &copy; 1999-2012, CSDN.NET, All Rights Reserved&nbsp;<a href='http://www.hd315.gov.cn/beian/view.asp?bianhao=010202001032100010' target='_blank'><img src='http://csdnimg.cn/pubfooter/images/gongshang_logos.gif' alt='GongshangLogo' alt='' title='' /></a></dd>");
//document.write("<dd><a href='http://www.hd315.gov.cn/beian/view.asp?bianhao=010202001032100010' target='_blank'><img src='http://www.csdn.net/ui/images/gongshang_logos.gif' alt='GongshangLogo' alt='' title='' /></a></dd>");
document.write("</dl>");
document.write("</div>");
//document.write('<script id="noticeScript" type="text/javascript"  btnId="header_notice_num" wrapId="note1" count="5" subcount="5" src="http://static.csdn.net/rabbit/note/js/note.js"></script>');
document.write('<script type="text/javascript" charset="utf-8" src="http://static.csdn.net/rabbit/note/js/renotemq.js">');
document.write('<script type="text/javascript" charset="utf-8" src="http://csdnimg.cn/pubfooter/js/tracking.js"></script>');

/**
 * 为频道页(业界，移动开发，云计算，软件研发)和文章内容页中加新首页入口提示信息
 */
$( function () {
    var location = window.location.href;
    var routing = {
        'news': /^http:\/\/(news\.csdn\.net)\/?\w*/g,
        'mobile': /^http:\/\/(mobile\.csdn\.net)\/?\w*/g,
        'cloud': /^http:\/\/(cloud\.csdn\.net)\/?\w*/g,
        'sd': /^http:\/\/(sd\.csdn\.net)\/?\w*/g,
        'article': /^http:\/\/(www\.csdn\.net\/article)\w*/g
    };

    for ( var i in routing )
    {
        if ( routing[ i ].test( location ) )
        {
            createLayer();
            break;
        }
    }

    function createLayer () {
        var layer = '<div id="new_layer" style="background: #fffbcc;border: 1px #e6db55 solid; border-top:none;position: relative;margin: 0 auto 5px auto; width: 950px;line-height: 1.5em; padding:3px 5px; text-align:center; font-size:14px; display: none;"><a href="http://www1.csdn.net/"  target="_blank" style="color: #963;">点击这里，来体验我们CSDN的新首页吧</a><a href="#" style=" color: #C93; position:absolute; right:10px;" title="关闭" id="close">X</a></div>';

        $( '#new_layer' ).length > 0 ? $( '.wrap' ).first().before( $( '#new_layer' ) ) : $( '.wrap' ).first().before( layer );

        // 关闭“新首页提示功能”
        var close = $( 'a#close' );
        var infoLayer = $( 'div#new_layer' );

        ( Math.random()*100 <= 45 ) && infoLayer.show();

        close.click( function () {
            infoLayer.fadeOut( 400 );
            return false;
        } );
    };
} );

